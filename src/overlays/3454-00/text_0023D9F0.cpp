#include "include_asm.h"
#include "overlays/3454-00/text_0023D9F0.h"
#include "types.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/blur.h"
#include "overlays/lib/model.h"
#include "main/object.h"
#include "overlays/3454-00/battle_data.h"
#include "overlays/lib/battle_setup.h"
#include "overlays/lib/camera.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/3454-00/battle_checks.h"
#include "main/packet.h"

s32 func_00243E90(void* object, void* entry, s32 type, s32 flags);

void func_4486A0(void* object);

void func_448250(void* object);

struct Battle23D9F0Object;

struct Battle23D9F0Object2
{
    s32 unk00;
    u8 unk04[0x20];
    s32 unk24;
    u8 unk28[0xA8];
    Battle23D9F0Object* unkd0;
};

struct Battle23D9F0Object
{
    u8 unk00[0x8];
    void* unk08;
    u8 unk0c;
    u8 unk0d[0x3];
    s32 unk10;
};

extern u8 D_15E430[];

void operator delete[](void* object);

extern u8 D_15D788[];

void operator delete(void* object);

extern u8 D_15BE60[];

extern u8 D_15BE50[];
extern u8 D_15BE40[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0023D9F0(Battle23D9F0Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15E430;
        s32 value24 = self->unk24;

        if (value24 != 0)
        {
            operator delete[]((void*)(value24 - 0x10));
        }

        Battle23D9F0Object* target = self->unkd0;

        if (target != 0)
        {
            if (target != 0)
            {
                target->unk10 = (s32)D_15D788;

                if (target->unk0c == 0)
                {
                    operator delete[](target->unk08);
                }
            }

            operator delete(target);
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

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0023DAE0);

struct Battle23DF60Object
{
    u8 unk00[0x8];
    void* unk08;
    u8 unk0c;
    u8 unk0d[0x3];
    s32 unk10;
};

extern u8 D_15D788[];

void operator delete[](void* object);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0023DF60(Battle23DF60Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk10 = (s32)D_15D788;

        if (self->unk0c == 0)
        {
            operator delete[](self->unk08);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0023DFD0);

/** @brief Release the buffer's allocation. */
LibLinkNode::~LibLinkNode()
{
    if (links)
    {
        ::operator delete[](reinterpret_cast<u8*>(links) - 0x10);
    }
}

extern s32 D_1B6484;
extern s32 D_1B6480;
extern u8 D_3E6610[];
extern u8 D_3E6650[];

void func_0023E4F0(void* self, void* object, void* object2)
{
    if (D_1B6484 != D_1B6468->unk18->unk04)
    {
        ((LibCamera*)object)->build_stepped_matrices(D_1B6480, (LibMatrix44Value*)D_3E6610, (LibMatrix44Value*)D_3E6650);
        D_1B6484 = D_1B6468->unk18->unk04;
    }

    ((LibModel*)self)->LibModel::build_packet(object, object2);
}

struct Battle23E580Object
{
    u8 unk00[0x80];
    s32 unk80;
};

struct Battle23E580Object2
{
    s64 unk00;
    u8 unk08[0x8];
    u8 unk10[1];
};

void* func_0023E580(Battle23E580Object* self, Battle23E580Object2* object, u32 value)
{
    if (self->unk80 != 0)
    {
        return object;
    }

    object->unk00 = (s64)(value + 0x780) << 0x20 | 0x3000000A;
    return object->unk10;
}

struct Battle23E5D0Object
{
    u8 unk00[0x80];
    s32 unk80;
};

struct Battle23E5D0Object2
{
    s64 unk00;
    u8 unk08[0x8];
    FieldVec4A unk10;
    FieldVec4A unk20;
    FieldVec4A unk30;
    FieldVec4A unk40;
    FieldVec4A unk50;
    FieldVec4A unk60;
    FieldVec4A unk70;
    FieldVec4A unk80;
    FieldVec4A unk90;
    FieldVec4A unka0;
    u8 unkb0[1];
};

void* func_0023E5D0(Battle23E5D0Object* self, Battle23E5D0Object2* object)
{
    if (self->unk80 != 0)
    {
        return object;
    }

    object->unk00 = 0x1000000A;
    clear_vector((LibVector4*)&object->unk10);
    *(s32*)((u8*)object + 0x1C) = 0x6C040034;
    object->unk20 = *(FieldVec4A*)0x3E6610;
    object->unk30 = *(FieldVec4A*)0x3E6620;
    object->unk40 = *(FieldVec4A*)0x3E6630;
    object->unk50 = *(FieldVec4A*)0x3E6640;
    clear_vector((LibVector4*)&object->unk60);
    *(s32*)((u8*)object + 0x6C) = 0x6C04003D;
    object->unk70 = *(FieldVec4A*)0x3E6650;
    object->unk80 = *(FieldVec4A*)0x3E6660;
    object->unk90 = *(FieldVec4A*)0x3E6670;
    object->unka0 = *(FieldVec4A*)0x3E6680;
    return object->unkb0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0023E680);

struct Battle23E6F0Object;
struct Battle23E6F0Object3;

struct Battle23E6F0Object4
{
    u8 unk00[0x820];
    Battle23E6F0Object* unk820[1];
};

struct Battle23E6F0Object
{
    s32 unk00;
    Battle23E6F0Object3* unk04;
};

struct Battle23E6F0Object2
{
    u8 unk00[0x14];
    s32 unk14;
};

struct Battle23E6F0Object3
{
    s32 unk00;
    u8 unk04[0x8];
    Battle23E6F0Object2* unk0c;
    u8 unk10[0x10];
};

struct Battle23E6F0Object5
{
    s32 unk00;
};

s32 func_0023E6F0(Battle23E6F0Object4* self, s32 value, s16 value2, Battle23E6F0Object5* object)
{
    Battle23E6F0Object* target = self->unk820[value2];
    Battle23E6F0Object2* target3 = 0;

    if (target != 0)
    {
        Battle23E6F0Object3* target2 = target->unk04;

        if (target2 != 0)
        {
            s32 state = target->unk00;
            s32 state2 = 0;

            if (0 < state)
            {
            loop_3:

                if (target2->unk00 == value)
                {
                    target3 = target2->unk0c;
                }
                else
                {
                    state2++;
                    target2++;

                    if (state2 < state)
                    {
                        goto loop_3;
                    }
                }
            }
        }
    }

    if (target3 != 0)
    {
        object->unk00 = (s32)target3 + target3->unk14 | 0x20000000;
        return ((LibTextureCache*)g_texture_cache)->acquire_clut((struct LibImageHeader*)target3, value2, 1);
    }

    return 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0023E7B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0023F670);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0023F930);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0023FC00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00240760);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00240D80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00241C20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00242030);

class Battle2422C0Object;
struct Battle2422C0Object2;

class Battle2422C0Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x8C];
    Battle2422C0Object2* unk90[10];
    float unkb8;
    s8 unkbc[2];
    s8 unkbe;
    u8 unkbf;
    u8 unkc0[0x24];
    s32 unke4;
    u8 unke8[0xAC];
    Battle2422C0Object* unk194;
};

class Battle2422C0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

struct Battle2422C0Object2
{
    s32 unk00;
    u8 unk04[0x4];
    s32 unk08;
    s32 unk0c;
    u8 unk10[0x5];
    s8 unk15;
};

u8 func_00242030(void* object0);

u8 func_00241C20(s32 value0);

void func_00240760(s32 value0, s32 value1);

void func_00240D80(s32 value0, s32 value1);

void func_0023FC00(s32 value0, s32 value1);

void func_002422C0(Battle2422C0Object3* value)
{
    s32 state;
    BattleData_68* target2 = D_1B6468->unk68;

    if (target2->unk01 >= 9)
    {
        value->unkbe = 0;
        Battle2422C0Object* target = value->unk194;

        if (target != 0)
        {
            lib_object_detach_owner(target);
            value->unk194->func_slot10();
            value->unk194 = 0;
        }

        lib_object_detach_owner(value);
        value->func_slot10();
        return;
    }

    if (!(target2->unk02 & 9))
    {
        if (value->unke4 == 0)
        {
            state = func_00242030(value) & 0xFF;
        }
        else
        {
            state = func_00241C20((s32)value) & 0xFF;
        }

        if (state != 0)
        {
            value->unkbe = 0;
            lib_object_detach_owner(value);
            value->func_slot10();
            return;
        }
    }

    if (!(value->unkb8 <= 0.0f))
    {
        value->unkbc[value->unkbf] = 0;
        Battle2422C0Object2* target3 = value->unk90[value->unkbf];
        target3->unk08 = target3->unk00 + 0x40;
        target3->unk0c = target3->unk08;
        target3->unk15 = 1;
        resident_packet_set_alpha_2((ResidentPacket*)target3, *(s64*)0x4ED330);

        if (value->unke4 == 0)
        {
            func_00240760((s32)value, (s32)target3);
            func_00240D80((s32)value, (s32)target3);
        }
        else
        {
            func_0023FC00((s32)value, (s32)target3);
            func_00240D80((s32)value, (s32)target3);
        }

        value->unkbc[value->unkbf] = 1;
        value->unkbe = 1;
        return;
    }

    value->unkbe = 0;
}

class Battle242470Object;
class Battle242470Object2;

struct Battle242470Object3
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
    u8 unkd4[0x60];
    Battle242470Object* unk134[4];
    Battle242470Object2* unk144;
};

class Battle242470Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

class Battle242470Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

extern u8 D_15E720[];
extern u8 D_15E79C[];
extern u8 D_15C470[];
extern u8 D_15C4EC[];

void func_001FEE00(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00242470(Battle242470Object3* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15E720;
        self->unkd0 = (s32)D_15E79C;

        for (s32 i = 0; i < 4; i++)
        {
            Battle242470Object* target = self->unk134[i];

            if (target != 0)
            {
                target->func_slot10();
                self->unk134[i] = 0;
            }
        }

        Battle242470Object2* target2 = self->unk144;

        if (target2 != 0)
        {
            target2->func_slot10();
            self->unk144 = 0;
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_15C470;
            self->unkd0 = (s32)D_15C4EC;
            func_001FEE00(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00242570);

struct Battle242A20Object
{
    s32 unk00;
    u8 unk04[0x68];
    s16 unk6c;
    u8 unk6e[0x4A];
    s32 unkb8;
    u8 unkbc[0x14];
    s32 unkd0;
    u8 unkd4[0xC];
    s8 unke0;
    s8 unke1;
    s8 unke2;
    s8 unke3;
    u8 unke4[0x4];
    s32 unke8;
    u8 unkec[0x40];
    s32 unk12c;
    s32 unk130;
    s32 unk134;
    s32 unk138;
    s32 unk13c;
    s32 unk140;
    s32 unk144;
    u8 unk148[0x4C];
    s32 unk194;
};

struct Battle1FF220Object;

void* func_001FF220(Battle1FF220Object* self);

extern u8 D_15E720[];

extern u8 D_15E79C[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00242A20(Battle242A20Object* self)
{
    func_001FF220((Battle1FF220Object*)self);
    self->unk00 = (s32)D_15E720;
    self->unkd0 = (s32)D_15E79C;
    self->unk6c = 0x4010;
    self->unke0 = 0;
    self->unke1 = 0;
    self->unke2 = 0;
    self->unke3 = 0;
    self->unk194 = 0;
    self->unkb8 = 0;
    self->unk134 = 0;
    self->unk138 = 0;
    self->unk13c = 0;
    self->unk140 = 0;
    s32 state = 0;
    s32 result = ((LibProtectedValues*)(D_1B6468->unk10))->get_checked_word();

    for (s32 i = 0; i < 4; i++)
    {
        if (result & (1 << i))
        {
            state++;
        }
    }

    BattleData_4* target = D_1B6468->unk04;
    self->unk130 = target->unk00 | target->unk02;
    self->unke8 = state;
    self->unk12c = 0;
    self->unk144 = 0;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00242B00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_002435C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_002439A0);

struct Battle243BA0Object
{
    s32 unk00;
    u8 unk04[0x68];
    s16 unk6c;
    u8 unk6e[0x4A];
    s32 unkb8;
    u8 unkbc[0x14];
    s32 unkd0;
    u8 unkd4[0xC];
    s8 unke0;
    s8 unke1;
    s8 unke2;
    s8 unke3;
    u8 unke4[0x2C];
    s32 unk110;
    u8 unk114[0x4];
    s8 unk118;
    s8 unk119;
    s8 unk11a;
};

void* func_001FF220(Battle1FF220Object* self);

extern u8 D_15E7B0[];

extern u8 D_15E82C[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00243BA0(Battle243BA0Object* self)
{
    func_001FF220((Battle1FF220Object*)self);
    self->unk00 = (s32)D_15E7B0;
    self->unkd0 = (s32)D_15E82C;
    self->unk6c = 0x4012;
    self->unke0 = 0;
    self->unke1 = 0;
    self->unke2 = 0;
    self->unke3 = 0;

    switch (D_1B6468->unk68->unk05)
    {
        case 1:
            self->unk11a = 0x53;
            break;
        case 2:
            self->unk11a = 0x54;
            break;
        case 3:
            self->unk11a = 0x55;
            break;
    }

    self->unkb8 = 0;
    self->unk110 = 0;
    self->unk118 = 0;
    self->unk119 = 0;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00243C70);

struct Battle243D50Object3;
struct Battle243D50Object4;

struct Battle243D50Object2
{
    Battle243D50Object3* unk00;
    u8 unk04[0x10];
};

struct Battle243D50Object
{
    u8 unk00[0x8];
    Battle243D50Object2 unk08[5];
    u8 unk6c[0xC];
    Battle243D50Object4* unk78[1];
};

struct Battle243D50Object3
{
    u64 unk00[1];
};

struct Battle243D50Object4
{
    s32 unk00[1];
};

extern u16 D_3DC8C8[];

u8 func_00243D50(Battle243D50Object* self, s32 value, s32 value2, s32 value3)
{
    if (value >= 0 && value <= 4 && value3 > -1 && value2 >= 0 && value2 < D_3DC8C8[value] && (self->unk08[value].unk00->unk00[(u32)value2 >> 6] >> (value2 & 0x3F)) & 1 && value3 == self->unk78[value]->unk00[value2])
    {
        return 1;
    }

    return 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00243E00);

s32 func_00243E70(void* object, void* entry, s32 type, s32 flags)
{
    return func_00243E90(object, entry, type, flags);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00243E90);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00244040);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_002440D0);

void func_00244210(void* object)
{
    func_4486A0((u8*)object + 0x5A4);
    func_448250(object);
}

struct Battle244290Object2;

void func_00244290(Battle244290Object2* self, s32 value);

void func_00244240(void* self)
{
    for (s32 i = 0; i < 5; i++)
    {
        func_00244290((Battle244290Object2*)self, i);
    }
}

struct Battle244290Object4;

struct Battle244290Object3
{
    u8 unk00[0x14];
};

struct Battle244290Object2
{
    Battle244290Object3 unk00[1];
};

struct Battle244290Object
{
    s32 unk00;
    u8 unk04[0x4];
    Battle244290Object4* unk08;
};

struct Battle244290Object4
{
    u64 unk00[1];
};

float func_002440D0(void* object0, s32 value1, s32 value2);

void func_00244290(Battle244290Object2* self, s32 value)
{
    Battle244290Object* target = (Battle244290Object*)&self->unk00[value];

    for (void* i = 0; (s32)i < target->unk00; i = (u8*)i + 1)
    {
        if ((target->unk08->unk00[(u32)i >> 6] >> ((s32)i & 0x3F)) & 1)
        {
            func_002440D0(self, value, (s32)i);
        }
    }
}

struct Battle244340Object
{
    u8 unk00[0x64];
    void* unk64;
    u8 unk68[0x10];
    void* unk78;
};

void operator delete[](void* object);

struct Battle2443F0Object;

void* func_002443F0(Battle2443F0Object* self, s16 value);

void func_00142CB0(void* object0, void* object1, s32 value2, s32 value3);

void operator delete(void* object);

void* func_00244340(Battle244340Object* self, s16 value)
{
    if (self != 0)
    {
        s32 state = 0;
        Battle244340Object* target = self;

        do
        {
            operator delete[](target->unk64);
            target->unk64 = 0;
            operator delete[](target->unk78);
            state++;
            target->unk78 = 0;
            target = (Battle244340Object*)((u8*)target + 4);
        } while (state < 5);

        func_00142CB0(self, (void*)func_002443F0, 20, 5);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle2443F0Object
{
    u8 unk00[0x8];
    void* unk08;
    u8 unk0c;
    u8 unk0d[0x3];
    s32 unk10;
};

extern u8 D_15D3A0[];

void operator delete[](void* object);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002443F0(Battle2443F0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk10 = (s32)D_15D3A0;

        if (self->unk0c == 0)
        {
            operator delete[](self->unk08);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00244460);

struct Battle244680Object
{
    u8 unk00[0x8];
    s32 unk08;
    s8 unk0c;
    u8 unk0d[0x3];
    s32 unk10;
};

extern u8 D_15D3A0[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00244680(Battle244680Object* self)
{
    self->unk10 = (s32)D_15D3A0;
    self->unk08 = 0;
    self->unk0c = 0;
    return self;
}

struct Battle2446A0Object;

struct Battle2446A0Object3
{
    u8 unk00[0x446C];
    Battle2446A0Object* unk446c;
};

struct Battle2446A0Object
{
    u8 unk00[0x96];
    s8 unk96;
    u8 unk97[0x1];
    s8 unk98;
    s8 unk99;
    u8 unk9a[0x4];
    s8 unk9e;
    u8 unk9f[0x1];
    s32 unka0;
    s32 unka4;
    s32 unka8;
    s32 unkac;
    s32 unkb0;
    s32 unkb4;
    s32 unkb8;
    u8 unkbc[0x1C];
    s32 unkd8;
    s32 unkdc;
    u8 unke0[0x1C];
    float unkfc;
    u8 unk100[0x1C];
    s32 unk11c;
    u8 unk120[0x8];
    s32 unk128;
};

struct Battle2446A0Object2
{
    u8 unk00[0x44];
    Battle2446A0Object* unk44;
};

void func_002446A0(Battle2446A0Object2* self, Battle2446A0Object3* object, s32 value)
{
    Battle2446A0Object* target = object->unk446c;
    ((LibClass1727E0*)target)->func_004209C0(8, 8);
    target->unk128 = value;
    target->unk96 = 0;
    target->unk99 = 0;
    target->unkd8 = 0x3F4CCCCD;
    target->unk11c = 0x3E3851EC;
    target->unkb4 = 0x80C8406A;
    target->unkb0 = 0x68806469;
    target->unka0 = 0xBF333333;
    target->unka4 = 0xBFF33333;
    target->unka8 = 0x3F333333;
    target->unkac = 0;
    target->unk98 = 1;
    target->unk9e = 1;
    target->unkb8 = 0x808080;
    target->unkdc = 0;
    target->unkfc = -4.0f;
    g_renderer_extra_enabled = 0;
    self->unk44 = target;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00244780);

struct Battle244930Object;
class Battle244930Object2;

struct Battle244930Object3
{
    s32 unk00;
    u8 unk04[0x3C];
    Battle244930Object2* unk40;
    Battle244930Object* unk44;
};

struct Battle244930Object
{
    u8 unk00[0x96];
    s8 unk96;
    u8 unk97[0x91];
    s32 unk128;
};

class Battle244930Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

extern u8 D_15E840[];
extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00244930(Battle244930Object3* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15E840;
        Battle244930Object* target2 = self->unk44;

        if (target2 != 0)
        {
            target2->unk96 = 0;
            target2->unk128 = 0;
            g_renderer_extra_enabled = 0;
        }

        Battle244930Object2* target = self->unk40;

        if (target != 0)
        {
            target->func_slot10();
            self->unk40 = 0;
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

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00244A00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00244BB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00245030);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_002454E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00245610);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_002458F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00245E50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_002462E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_002467F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00247670);

struct Battle247A00Object3;
struct Battle247A00Object2;

struct Battle247A00Object
{
    u8 unk00[0x30];
    FieldVec4A unk30;
    Battle247A00Object2* unk40;
    u8 unk44[0x4];
    s32 unk48;
    float unk4c;
    u8 unk50[0x20];
    FieldVec4A unk70;
    FieldVec4A unk80;
    FieldVec4A unk90;
    u8 unka0[0xAC];
    Battle247A00Object3* unk14c;
    u8 unk150[0xC];
    float unk15c;
    u8 unk160[0x4];
    s32 unk164;
    u8 unk168[0x1C];
    float unk184;
    float unk188;
    float unk18c;
    float unk190;
    s32 unk194;
    float unk198;
    float unk19c;
    float unk1a0;
    u8 unk1a4[0xC];
    s32 unk1b0;
    u8 unk1b4[0x88];
    float unk23c;
};

struct Battle247A00Object3
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x628];
    float unk698;
};

struct Battle247A00Object2
{
    u8 unk00[0x278];
    float unk278;
};

void func_00247A00(Battle247A00Object* self)
{
    FieldVec4A vector = self->unk14c->unk60;
    float scale = 25.0f + self->unk14c->unk698;

    if (!(scale <= 190.0f))
    {
        vector.y -= 0.64f * scale;
    }
    else
    {
        vector.y -= 0.56f * scale;
    }

    self->unk30 = vector;
    self->unk70 = vector;
    self->unk184 = 24.0f;
    self->unk188 = 24.0f;
    self->unk18c = 40.0f;
    self->unk190 = 40.0f;
    self->unk194 = 0x3E4CCCCD;
    self->unk198 = 24.0f;
    self->unk19c = 2.0f;
    self->unk164 = 0;
    self->unk4c = 1.0f;
    self->unk1a0 = 1.0f;
    self->unk48 = 0;
    self->unk1b0 = 0;
    self->unk23c = self->unk40->unk278 * (self->unk15c * ((scale + 0.38f * scale) / 416.0f));
    clear_vector((LibVector4*)&self->unk80);
    self->unk80.w = 1.0f;
    clear_vector((LibVector4*)&self->unk90);
    self->unk90.w = 1.0f;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00247B30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00248220);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_002484F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_002485E0);

struct Battle2488C0Object3;

struct Battle2488C0Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x628];
    float unk698;
};

struct Battle2488C0Object
{
    u8 unk00[0x40];
    Battle2488C0Object3* unk40;
    u8 unk44[0x1C];
    float unk60;
    float unk64;
    float unk68;
    u8 unk6c[0x4];
    FieldVec4A unk70;
    u8 unk80[0x10];
    float unk90;
    float unk94;
    float unk98;
    float unk9c;
    FieldVec4A unka0;
    u8 unkb0[0xAC];
    float unk15c;
    u8 unk160[0x4];
    float unk164;
    u8 unk168[0x38];
    s32 unk1a0;
};

struct Battle2488C0Object3
{
    u8 unk00[0x278];
    float unk278;
};

extern float D_3DC8A8[];
extern float D_3DC8B8[];

float func_004CC2D0(void* object0, float value1);

void func_002488C0(Battle2488C0Object* self, Battle2488C0Object2* object, s32 value)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;
    float value698 = object->unk698;
    self->unk1a0 = 0x3F99999A;
    float scale2 = D_3DC8A8[value];
    float scale = D_3DC8B8[value];
    self->unk90 = 0.0f;
    self->unk94 = 0.55f * -value698;
    self->unk98 = 0.0f;
    self->unk9c = 1.0f;
    self->unk70 = object->unk60;
    self->unka0 = object->unk60;
    self->unka0.y -= 0.74f * value698;
    vector = self->unk70;
    vector.x += self->unk90;
    vector.y += self->unk94;
    vector.z += self->unk98;
    float scale3 = self->unk40->unk278 * (self->unk15c * ((value698 + 0.38f * value698) / 416.0f));
    func_004CC2D0(&vector2, 0.017453292f * (self->unk164 - 90.0f));
    func_004CC2D0(&vector3, 0.017453292f * scale);
    float scale4 = scale3 + scale2;
    self->unk60 = vector.x + vector2.z * (scale4 * vector3.z);
    self->unk64 = vector.y - vector3.w * scale4;
    self->unk68 = vector.z + vector2.w * (scale4 * vector3.z);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00248AA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00249180);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_002492C0);

struct Battle249480Object
{
    u8 unk00[0xD0];
    FieldVec4A unkd0;
    FieldVec4A unke0;
    u8 unkf0[0xD0];
    float unk1c0;
    float unk1c4;
    float unk1c8;
};

struct Battle249480Object2
{
    FieldVec4A unk00;
};

struct Battle249480Object3
{
    FieldVec4A unk00;
};

void func_00249480(Battle249480Object* self, Battle249480Object2* object, Battle249480Object3* object2, float amount, float amount2)
{
    float scale = amount2;

    if (!(self->unk1c0 < amount))
    {
        if (amount <= 0.0f)
        {
            goto block_3;
        }
    }
    else
    {
    block_3:

        if (amount <= 0.0f)
        {
            clear_vector((LibVector4*)&self->unkd0);
            self->unk1c0 = 0.0f;
            self->unk1c4 = 0.0f;
            return;
        }

        self->unkd0 = object->unk00;
        self->unk1c0 = amount;
        self->unk1c4 = amount;

        if (scale < 0.0f)
        {
            scale = 0.0f;
        }
        else if (!(scale <= 1.0f))
        {
            scale = 1.0f;
        }

        self->unk1c8 = scale;

        if (object2 != 0 && object2->unk00.w != 999.9f)
        {
            self->unke0 = object2->unk00;
            return;
        }

        *(s32*)((u8*)self + 0xEC) = 0x4479F99A;
    }
}

class Battle249560Object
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

void func_00249480(Battle249480Object* self, Battle249480Object2* object, Battle249480Object3* object2, float amount, float amount2);

void func_00249560(void* self, void* object, Battle249560Object* object2, float amount, float amount2)
{
    FieldVec4A vector;

    if (object2 != 0)
    {
        if (object2->unk61 == 0)
        {
            object2->func_slot60();
        }

        vector.x = object2->unk9c;
        vector.y = object2->unkac;
        vector.z = object2->unkbc;
        vector.w = 1.0f;
    }
    else
    {
        vector.w = 999.9f;
    }

    func_00249480((Battle249480Object*)self, (Battle249480Object2*)object, (Battle249480Object3*)&vector, amount, amount2);
}

struct Battle249620Object
{
    u8 unk00[0x148];
    s32 unk148;
};

void func_00249620(Battle249620Object* self, s32 value)
{
    if (value != 0)
    {
        self->unk148 = value;
    }
}

struct Battle249640Object2
{
    u8 unk00[0x558];
    u8 unk558;
};

struct Battle249640Object
{
    u8 unk00[0x148];
    Battle249640Object2* unk148;
};

class BattleActor;

u8 func_00291010(BattleActor* self);

struct BattleObjectB84;

u8 func_00290FD0(const BattleObjectB84* object);

void func_00249640(Battle249640Object* self, Battle249640Object2* object)
{
    bool state = 0;

    if (D_1B6468->unk68->unk00 == object->unk558)
    {
        state = 1;
    }
    else if (D_1B6468->get_unk68()->unk07_bits.bit6 != 0 && !func_00291010((BattleActor*)object) && !func_00290FD0((const BattleObjectB84*)object))
    {
        state = 1;
    }

    if (state)
    {
        self->unk148 = object;
    }
}

struct Battle2496F0Object;
struct Battle2496F0Object3;

struct Battle2496F0Object2
{
    u8 unk00[0xF0];
    FieldVec4A unkf0;
    u8 unk100[0x48];
    Battle2496F0Object* unk148;
    u8 unk14c[0x1C];
    float unk168;
    u8 unk16c[0x8C];
    float unk1f8;
    s32 unk1fc;
    s32 unk200;
};

struct Battle2496F0Object
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x9C0];
    FieldVec4A unka30;
    u8 unka40[0x148];
    Battle2496F0Object3* unkb88;
};

struct Battle2496F0Object3
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

void func_002496F0(Battle2496F0Object2* self, s32 value, s32 value2, float amount)
{
    FieldVec4A vector;
    Battle2496F0Object3* target2;
    FieldVec4A vector3;
    self->unk1fc = value;
    self->unk200 = value2;
    self->unk1f8 = amount;
    vector = self->unk148->unk60;

    if (value == 0)
    {
        Battle2496F0Object* target = self->unk148;
        target2 = target->unkb88;

        if (target2 != 0)
        {
            vector3 = target2->unk60;
        }
        else
        {
            vector3 = target->unka30;
        }
    }
    else
    {
        vector3 = self->unkf0;
    }

    float scale = 180.0f * atan2f(vector3.z - vector.z, vector3.x - vector.x) / 3.1415927f;
    scale -= 60.0f;

    if (scale < -90.0f)
    {
        scale += 180.0f;
    }
    else if (!(scale <= 90.0f))
    {
        scale -= 180.0f;
    }

    self->unk168 = scale;
}

struct Battle2497F0Object
{
    u8 unk00[0xF0];
    FieldVec4A unkf0;
    u8 unk100[0x50];
    float unk150;
    float unk154;
    u8 unk158[0xAC];
    s8 unk204;
};

struct Battle2497F0Object2
{
    FieldVec4A unk00;
};

void func_002497F0(Battle2497F0Object* self, Battle2497F0Object2* object, s8 value, float amount, float amount2)
{
    if (object != 0)
    {
        self->unkf0 = object->unk00;
        self->unk204 = value;
        self->unk154 = amount;
        self->unk150 = amount2;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00249820);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00249AD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00249C70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0024A140);

struct Battle24A5B0Object
{
    u8 unk00[0x24];
    float unk24;
    u8 unk28[0xC];
    float unk34;
    u8 unk38[0x2C];
    float unk64;
    u8 unk68[0xC];
    float unk74;
    u8 unk78[0x8];
    FieldVec4A unk80;
    u8 unk90[0xB0];
    s16 unk140;
    u8 unk142[0x6];
    s32 unk148;
    u8 unk14c[0x18];
    float unk164;
    float unk168;
    u8 unk16c[0x28];
    s32 unk194;
    float unk198;
    s32 unk19c;
    u8 unk1a0[0x65];
    u8 unk205;
    u8 unk206[0xA];
    s32 unk210;
    u8 unk214[0x18];
    float unk22c;
    u8 unk230[0x4];
    s32 unk234;
    s32 unk238;
};

s32 func_0024BFB0(void* object0);

s32 func_00248220(void* object0);

void func_00249180();

void func_002484F0(void* object0);

s32 func_00248AA0(void* object0, float value1, float value2);

s32 func_0024C1D0();

s32 func_0024CBA0();

s32 func_0024D940();

struct Battle24D4E0Object2;

void func_0024D4E0(Battle24D4E0Object2* value);

struct Battle24D7A0Object;

void func_0024D7A0(Battle24D7A0Object* self);

s32 func_0024CE20(void* object0);

s32 func_0024E280();

s32 func_0024EB80();

s32 func_0024DBF0();

void func_0024A140(void* object0);

void func_00249C70(void* object0);

void func_00249AD0(void* object0);

void func_0024A5B0(Battle24A5B0Object* self)
{
    u8 value205 = self->unk205;

    if (value205 != 0x12)
    {
        if (value205 == 10)
        {
            func_0024BFB0(self);
        }
        else if (self->unk148 != 0)
        {
            switch (value205)
            {
                case 0x10:
                    if (self->unk140 == 0)
                    {
                        self->unk64 = self->unk24 - 2500.0f;
                        self->unk74 = self->unk34 - 3800.0f;
                        self->unk194 = 0x3A83126F;
                        self->unk198 = 11.0f;
                        self->unk19c = 0x3CA3D70A;
                        self->unk140++;
                    }

                    break;
                case 0xE:
                    func_00248220(self);
                    break;
                case 0xF:
                    self->unk22c -= D_1B6468->unk58;

                    switch (self->unk140)
                    {
                        case 0:
                            func_00249180();
                            self->unk238 = self->unk148;
                            self->unk140++;
                        case 1:
                            self->unk234 = self->unk210;
                            self->unk168 = self->unk164;
                            self->unk140++;
                        case 2:
                            func_002484F0(self);
                            func_00248AA0(self, 0.0f, 1.0f);
                            break;
                    }

                    break;
                case 8:
                    func_0024C1D0();
                    break;
                case 9:
                    func_0024CBA0();
                    break;
                case 0x11:
                    func_0024D940();
                    break;
                case 0xD:
                case 7:
                    func_0024D4E0((Battle24D4E0Object2*)self);
                    break;
                case 0xB:
                case 1:
                    func_0024D7A0((Battle24D7A0Object*)self);
                    break;
                case 2:
                    func_0024CE20(self);
                    break;
                case 3:
                    func_0024E280();
                    break;
                case 5:
                case 4:
                    func_0024EB80();
                    break;
                case 0xC:
                case 0:
                    func_0024DBF0();
                    break;
            }
        }

        clear_vector((LibVector4*)&self->unk80);
        u32 value2052 = self->unk205;

        if (value2052 > 1 && (u32)(value2052 - 3) > 4 && value2052 != 0xD)
        {
            if (value2052 == 2)
            {
                if (D_1B6468->unk2c_bits.bit7 == 0)
                {
                    goto block_35;
                }

                goto block_37;
            }

        block_35:

            if (value2052 == 0x12)
            {
                goto block_37;
            }
        }
        else
        {
        block_37:
            func_0024A140(self);
        }

        func_00249C70(self);
        func_00249AD0(self);
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0024A850);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0024AD50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0024B3A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0024B930);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0024BFB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0024C1D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0024CBA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0024CE20);

struct Battle24D4E0Object;

struct Battle24D4E0Object2
{
    u8 unk00[0x60];
    float unk60;
    float unk64;
    float unk68;
    u8 unk6c[0x4];
    FieldVec4A unk70;
    u8 unk80[0x10];
    float unk90;
    float unk94;
    float unk98;
    float unk9c;
    FieldVec4A unka0;
    u8 unkb0[0x98];
    Battle24D4E0Object* unk148;
    u8 unk14c[0x18];
    float unk164;
    u8 unk168[0x38];
    float unk1a0;
    u8 unk1a4[0x61];
    u8 unk205;
};

struct Battle24D4E0Object
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x628];
    float unk698;
    u8 unk69c[0x4E8];
    LibCharacterRecord* unkb84;
};

float func_004CC2D0(void* object0, float value1);

void func_0024D4E0(Battle24D4E0Object2* value)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;
    FieldVec4A vector4;
    float scale3;
    float scale2;
    func_004CC2D0(&vector, 0.017453292f * value->unk164);
    Battle24D4E0Object* target = value->unk148;
    float scale = target->unk698;

    if (character_flags(target->unkb84) & 1)
    {
        scale = 85.0f;
    }

    value->unk1a0 = 1.0f;

    if (value->unk205 == 7)
    {
        value->unk90 = 100.0f * vector.w;
        value->unk94 = -scale;
        value->unk98 = -100.0f * vector.z;
    }
    else
    {
        value->unk90 = -40.0f * vector.w;
        value->unk94 = 0.38f * -scale;
        value->unk98 = 40.0f * vector.z;
    }

    value->unk9c = 1.0f;
    value->unk70 = value->unk148->unk60;
    value->unka0 = value->unk148->unk60;
    value->unka0.y -= 0.74f * value->unk148->unk698;
    vector2 = value->unk70;
    vector2.x += value->unk90;
    vector2.y += value->unk94;
    vector2.z += value->unk98;

    if (value->unk205 == 7)
    {
        scale3 = 16.0f;
        scale2 = 610.0f + 1.2f * scale;
    }
    else
    {
        scale3 = 7.5f;
        scale2 = 350.0f + 1.3f * scale;
    }

    func_004CC2D0(&vector3, 0.017453292f * (value->unk164 - 90.0f));
    func_004CC2D0(&vector4, 0.017453292f * scale3);
    value->unk60 = vector2.x + vector3.z * (scale2 * vector4.z);
    value->unk64 = vector2.y - vector4.w * scale2;
    value->unk68 = vector2.z + vector3.w * (scale2 * vector4.z);
}

struct Battle24D7A0Object2;

struct Battle24D7A0Object
{
    u8 unk00[0x60];
    float unk60;
    float unk64;
    float unk68;
    u8 unk6c[0x4];
    FieldVec4A unk70;
    u8 unk80[0x10];
    float unk90;
    float unk94;
    float unk98;
    float unk9c;
    FieldVec4A unka0;
    u8 unkb0[0x98];
    Battle24D7A0Object2* unk148;
    u8 unk14c[0x18];
    float unk164;
    u8 unk168[0x38];
    float unk1a0;
};

struct Battle24D7A0Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x628];
    float unk698;
};

float func_004CC2D0(void* object0, float value1);

void func_0024D7A0(Battle24D7A0Object* self)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;
    float scale;
    self->unk164 = 0.0f;
    self->unk1a0 = 1.0f;
    self->unk90 = 0.0f;
    self->unk94 = -100.0f;
    self->unk98 = 200.0f;
    self->unk9c = 1.0f;
    self->unk70 = self->unk148->unk60;
    self->unka0 = self->unk148->unk60;
    self->unka0.y -= 0.74f * self->unk148->unk698;
    vector = self->unk70;
    vector.x += self->unk90;
    vector.y += self->unk94;
    vector.z += self->unk98;

    if (D_1B6468->unk68->unk07_bits.bit6 != 0)
    {
        scale = 2160.0f;
    }
    else
    {
        scale = 2400.0f;
    }

    func_004CC2D0(&vector2, 0.017453292f * (self->unk164 - 90.0f));
    func_004CC2D0(&vector3, 0.2617994f);
    self->unk60 = vector.x + vector2.z * (scale * vector3.z);
    self->unk64 = vector.y - vector3.w * scale;
    self->unk68 = vector.z + vector2.w * (scale * vector3.z);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0024D940);

