#include "include_asm.h"
#include "overlays/3454-00/text_0021D990.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "overlays/lib/code_widgets.h"
#include "overlays/3454-00/battle_data.h"
#include "overlays/boot/boot.h"
#include "main/resident_data.h"
#include "overlays/lib/image_animation.h"
#include "main/object.h"
#include "overlays/lib/battle_setup.h"
#include "overlays/lib/vector.h"
#include "main/sound.h"
#include "overlays/lib/text_widget.h"
#include "main/heap.h"
#include "sdk/main/libkernl_00121940.h"
#include "ee.h"
#include "sdk/main/libm_guess_0013F3E0.h"

void func_4C4960(void* object);

extern u8 D_172870[];
extern u8 D_172600[];
extern u8 D_172410[];

void func_464B10(void* object);

void func_4D00B0(void* object);

void func_461830(void* embedded, void* adjusted);

typedef struct ByteSetterOwnertext_0021D990
{
    u8 unk00[0x3D];
    u8 unk3d;
} ByteSetterOwnertext_0021D990;

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_0021D990);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_0021DCB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_0021DE40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_0021E2C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_0021E410);

struct Battle21E570Object;

struct Battle21E570Object2Bitsf4
{
    u8 bit0 : 3;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

struct Battle21E570Object2
{
    u8 unk00[0x54];
    Battle21E570Object* unk54;
    u8 unk58[0x1C];
    s32 unk74[10];
    s32 unk9c;
    u8 unka0[0x54];
    union
    {
        u8 unkf4;
        Battle21E570Object2Bitsf4 unkf4_bits;
    };
    u8 unkf5[0xA];
    s8 unkff[1];
};

struct Battle21E570Object
{
    u8 unk00[0x194];
    float unk194;
    float unk198;
    float unk19c;
};

struct Battle21E570Object3
{
    u8 unk00[0xD50];
    s32 unkd50;
};

s32 func_0021D990(void* object0, s32 value1, void* object2);

void func_002492C0(void* object0, s32 value1, s32 value2);

class BattlePlayerActor;

bool func_00290C00(BattlePlayerActor* self);

void func_00276AF0(void* object0, s32 value1);

void func_0021E570(Battle21E570Object2* self, s32 value, Battle21E570Object3* object)
{
    s32 result = func_0021D990(self, value, object);

    if (result >= 0)
    {
        BattleData_18_108* target2 = D_1B6468->unk18->unk108;

        if (result == 0 || (target2 != 0 && target2->unk16 == 5))
        {
            if (target2 != 0 && target2->unk16 == 5)
            {
                target2->unk16 = 0;
            }

            func_002492C0(self->unk54, 7, 1);
            goto block_19;
        }

        if (result == 3)
        {
            self->unkff[value] = 0;
            return;
        }

        if (!func_00290C00((BattlePlayerActor*)object))
        {
            func_002492C0(self->unk54, 3, 1);
            Battle21E570Object* target = self->unk54;
            target->unk194 = 1.0f;
            target->unk198 = 110.0f;
            target->unk19c = 35.0f;
        }

        if (target2 != 0 && target2->unk16 == 9)
        {
            target2->unk16 = 0;
        }

        if (result == 1)
        {
            object->unkd50 = self->unk74[value];
            func_00276AF0(object, 1);
        }
        else
        {
            object->unkd50 = self->unk74[value];
            func_00276AF0(object, 2);
        }

    block_19:
        self->unk9c = 0;
        self->unkf4_bits.bit3 = 1;
        self->unkff[value] = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_0021E710);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_0021F1B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_0021F460);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_0021FBA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_002200F0);

struct Battle220570ObjectBitsf4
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

struct Battle220570Object
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    u8 unk14[44];
    FieldVec4A unk40;
    s32 unk50;
    s32 unk54;
    u8 unk58[0x4];
    s32 unk5c;
    s32 unk60;
    s32 unk64;
    s32 unk68;
    s32 unk6c;
    u8 unk70[0x4];
    s32 unk74;
    s32 unk78;
    s32 unk7c;
    s32 unk80;
    u8 unk84[0x18];
    s32 unk9c;
    s32 unka0;
    s32 unka4;
    s32 unka8;
    s32 unkac;
    s32 unkb0;
    s32 unkb4;
    u8 unkb8[0x4];
    s32 unkbc;
    s32 unkc0;
    s32 unkc4;
    s32 unkc8;
    s32 unkcc;
    s32 unkd0;
    s32 unkd4;
    s32 unkd8;
    s32 unkdc;
    u8 unke0[0x4];
    u16 unke4;
    u16 unke6;
    u16 unke8;
    u16 unkea;
    u16 unkec;
    u16 unkee;
    u16 unkf0;
    u16 unkf2;
    union
    {
        u8 unkf4;
        Battle220570ObjectBitsf4 unkf4_bits;
    };
    u8 unkf5[0x2];
    s8 unkf7;
    s8 unkf8;
    s8 unkf9;
    s8 unkfa;
    s8 unkfb;
    s8 unkfc;
    s8 unkfd;
    s8 unkfe;
    s8 unkff;
    s8 unk100;
};

extern u8 D_15BE40[];
extern u8 D_15BE50[];
extern u8 D_15BE60[];
extern u8 D_15DA40[];

s32 memset_guess(s32 value0, s32 value1, s32 value2);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00220570(Battle220570Object* self)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_15BE50;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_15BE60;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15DA40;
    self->unkbc = 0;
    self->unkc0 = 0;
    self->unkc4 = 0;
    self->unkc8 = 0;
    self->unkcc = 0;
    self->unkd0 = 0;
    memset_guess((s32)self->unk14, 0, 0x20);
    clear_vector((LibVector4*)&self->unk40);
    self->unk50 = *(s32*)&D_1B6468->unk18->unk70;
    self->unk54 = *(s32*)&D_1B6468->unk18->unk78;
    self->unk64 = 0;
    self->unk74 = 0;
    self->unk5c = 0;
    self->unk7c = 0;
    self->unkff = 0;
    self->unkf9 = 0;
    self->unk68 = 0;
    self->unk78 = 0;
    self->unk60 = 0;
    self->unk80 = 0;
    self->unk100 = 0;
    self->unkfa = 0;
    self->unk6c = 0;
    self->unkdc = 0xFF;
    self->unkb0 = 0;
    self->unk9c = 0;
    self->unkb4 = 0;
    self->unka0 = 0;
    self->unkfb = 0;
    self->unka4 = 0;
    self->unkfc = 0;
    self->unkf7 = 1;
    self->unka8 = 0;
    self->unkfd = 0;
    self->unkac = 0;
    self->unkfe = 0;
    self->unkf8 = 1;
    self->unkf4_bits.bit0 = 1;
    self->unkf4_bits.bit1 = 0;
    self->unkf4_bits.bit3 = 1;
    self->unkf4_bits.bit4 = 0;
    self->unkf4_bits.bit5 = 0;
    self->unkf4_bits.bit6 = 0;
    BattleData_4* target = D_1B6468->unk04;
    self->unke4 = target->unk00;
    self->unke6 = target->unk02;
    self->unke8 = target->unk04;
    self->unkea = target->unk06;
    self->unkec = target->unk08;
    self->unkee = target->unk0a;
    self->unkf0 = target->unk0c;
    self->unkf2 = target->unk0e;
    self->unkd4 = 0;
    self->unkd8 = ((LibProtectedValues*)(D_1B6468->unk10))->get_large_value();
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_00220790);

struct Battle220840ObjectBits2d
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

struct Battle220840Object
{
    u8 unk00[0x2D];
    union
    {
        u8 unk2d;
        Battle220840ObjectBits2d unk2d_bits;
    };
};

s32 func_00220840(Battle220840Object* self, s32 value)
{
    if (self->unk2d_bits.bit2 != 0 && D_1B6468->unk04->unk24_bits.bit4 != 0)
    {
        return resident_sound_play((ResidentSound*)g_sound, value, 7, 0, 0x7F, 0x40, 0);
    }

    return -1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_002208C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_00220A60);

struct Battle220C10Object
{
    u8 unk00[0x54];
    float unk54;
    float unk58;
};

void* func_00220C10(Battle220C10Object* self)
{
    self->unk58 = g_frame_ticks;
    self->unk54 = g_frame_ticks;
    return self;
}

struct Battle220C30Object
{
    u8 unk00[0x18];
    s32 unk18;
    s32 unk1c;
};

void operator delete(void* object);

struct Battle1DF530Object;

s32 func_001DF530(Battle1DF530Object* self, u32 value, s32 value2);

void func_00220C30(Battle220C30Object* self)
{
    void* value18 = (void*)self->unk18;

    if (value18 != 0)
    {
        operator delete((void*)value18);
        self->unk18 = 0;
    }

    self->unk1c = 0;
    s32 result2 = 0;

    if (g_field_allocation_heap != 0)
    {
        result2 = (s32)resident_heap_allocate((void*)g_field_allocation_heap, 0x455C8);
    }

    if (result2 != 0)
    {
        FlushCache(0);
        self->unk1c = (result2 + 0x7F) & ~0x7F;
        self->unk18 = result2;
        return;
    }

    s32 valuee0 = D_1B6468->unk18->unke0;

    if (valuee0 != 0)
    {
        result2 = (s32)resident_heap_allocate((void*)valuee0, 0x455C8);

        if (result2 != 0)
        {
            FlushCache(0);
            self->unk1c = (result2 + 0x7F) & ~0x7F;
            self->unk18 = result2;
        }
    }

    if (result2 == 0)
    {
        s32 result = func_001DF530((Battle1DF530Object*)D_1B6468->unk18, 0x45548, 0x80);

        if (result != 0)
        {
            FlushCache(0);
            self->unk1c = result;
            self->unk18 = result;
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_00220D50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_002210E0);

struct Battle221250Object2
{
    u8 unk00[0x20];
    void* unk20;
};

struct Battle221250ObjectBase
{
    u8 unk00[0x10];
};

class Battle221250Object : public Battle221250ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24(s32 value0, s32 value1);

};

void func_00225AB0(void* object0, s32 value1, s32 value2, s32 value3);

void func_00221250(Battle221250Object2* self, s32 value)
{
    func_00225AB0(self->unk20, value, 0xFFF861, 1);
    ((Battle221250Object*)g_update_list)->func_slot24((s32)self->unk20, -1);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_002212A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_002217B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_00221920);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_00221A00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_00221C10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_002225D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_00222BC0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_00222F80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_00223260);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_00223730);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_002238E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_00223D70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_00223F20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_00224090);

struct Battle224120Object5
{
    u8 unk00[0x1370];
    s32 unk1370;
};

struct Battle224120Object
{
    u8 unk00[0x10];
    u16 unk10;
    u8 unk12[0x2];
    u8 unk14[2];
    u16 unk16;
};

struct Battle224120Object2
{
    u8 unk00[0x2];
    u16 unk02;
    u8 unk04;
};

struct Battle224120Object3
{
    u16 unk00;
    u16 unk02;
    u8 unk04;
};

struct Battle224120Object4
{
    u16 unk00;
};

void func_00224120(Battle224120Object5* self)
{
    for (s32 i = 0; self->unk1370 - 2 >= i; i++)
    {
        s32 state2 = self->unk1370 - 1;

        if (state2 >= i + 1)
        {
            Battle224120Object* target3 = (Battle224120Object*)(state2 * 6);
            target3 = (Battle224120Object*)((s32)self + (s32)target3);

            do
            {
                u16 value16 = target3->unk16;
                Battle224120Object2* target2 = (Battle224120Object2*)target3->unk14;
                Battle224120Object3* target = (Battle224120Object3*)((s32)target2 - 6);

                if (value16 < target3->unk10)
                {
                    Battle224120Object4* target4 = (Battle224120Object4*)target3->unk14;
                    u16 state3 = target4->unk00;
                    u8 value4 = target2->unk04;
                    target4->unk00 = target->unk00;
                    target2->unk02 = target->unk02;
                    target2->unk04 = target->unk04;
                    target->unk00 = state3;
                    target->unk02 = value16;
                    target->unk04 = value4;
                }

                state2--;
                target3 = (Battle224120Object*)((u8*)target3 - 6);
            } while (state2 >= i + 1);
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_002241D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_00224340);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_00224500);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_00224630);

struct Battle224920Object8;
struct Battle224920Object7;
struct Battle224920Object5;

struct Battle224920Object6
{
    u8 unk00[0x1334];
    Battle224920Object7* unk1334;
    u8 unk1338[0x18];
    Battle224920Object8* unk1350;
    Battle224920Object5* unk1354;
    s32 unk1358;
};

struct Battle224920Object8
{
    s16 unk00;
};

struct Battle224920Object
{
    s8 unk00;
};

struct Battle224920Object2
{
    s8 unk00;
};

struct Battle224920Object7
{
    s16 unk00[9];
    s16 unk12[1];
};

struct Battle224920Object3
{
    s8 unk00;
    u8 unk01[0x3A];
};

struct Battle224920Object4
{
    s8 unk00;
};

struct Battle224920Object5
{
    u8 unk00[0x38];
    u8 unk38;
    u8 unk39;
};

void func_00224920(Battle224920Object6* self, s32 value, u32 value2, u16 value3)
{
    s32 value1358 = self->unk1358;
    s32 state = self->unk1350->unk00;

    switch (value1358)
    {
        case 1:
            Battle224920Object* target5 = (Battle224920Object*)(state + (s32)self->unk1334 + 0x27);
            target5->unk00 = value2;
            Battle224920Object2* target4 = (Battle224920Object2*)(state + (s32)self->unk1334 + 0x31);
            target4->unk00 = value3;
            break;
        case 4:
            self->unk1334->unk00[state - 1] = value2;
            self->unk1334->unk12[state] = value3;
            break;
        case 3:
            Battle224920Object3* target2 = (Battle224920Object3*)(state + (s32)self->unk1334);
            target2++;
            target2->unk00 = value2;
            Battle224920Object4* target3 = (Battle224920Object4*)(state + (s32)self->unk1334 + 0x45);
            target3->unk00 = value3;

            if (value > 0)
            {
                s32 state2 = value - 1;
                Battle224920Object5* target = self->unk1354;
                s32 value38 = target->unk38;

                if (state2 != value38)
                {
                    target->unk39 = value38;
                    self->unk1354->unk38 = state2;
                }
            }

            break;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_002249E0);

class Battle224B50Object;
class Battle224B50Object2;
class Battle224B50Object3;
class Battle224B50Object4;
class Battle224B50Object5;
class Battle224B50Object6;

struct Battle224B50Object7
{
    s32 unk00;
    u8 unk04[0x1334];
    Battle224B50Object* unk1338;
    Battle224B50Object2* unk133c;
    Battle224B50Object3* unk1340;
    Battle224B50Object4* unk1344;
    Battle224B50Object5* unk1348;
    Battle224B50Object6* unk134c;
};

class Battle224B50Object
{
public:
    virtual void func_slot08(s32 value0);
};

struct Battle224B50Object2Base
{
    u8 unk00[0x10];
};

class Battle224B50Object2 : public Battle224B50Object2Base
{
public:
    virtual void func_slot08(s32 value0);
};

struct Battle224B50Object3Base
{
    u8 unk00[0x10];
};

class Battle224B50Object3 : public Battle224B50Object3Base
{
public:
    virtual void func_slot08(s32 value0);
};

struct Battle224B50Object4Base
{
    u8 unk00[0x10];
};

class Battle224B50Object4 : public Battle224B50Object4Base
{
public:
    virtual void func_slot08(s32 value0);
};

struct Battle224B50Object5Base
{
    u8 unk00[0x10];
};

class Battle224B50Object5 : public Battle224B50Object5Base
{
public:
    virtual void func_slot08(s32 value0);
};

struct Battle224B50Object6Base
{
    u8 unk00[0x10];
};

class Battle224B50Object6 : public Battle224B50Object6Base
{
public:
    virtual void func_slot08(s32 value0);
};

extern u8 D_15DA90[];
extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00224B50(Battle224B50Object7* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15DA90;
        Battle224B50Object* target = self->unk1338;

        if (target != 0)
        {
            if (target != 0)
            {
                target->func_slot08(1);
            }

            self->unk1338 = 0;
        }

        Battle224B50Object2* target2 = self->unk133c;

        if (target2 != 0)
        {
            if (target2 != 0)
            {
                target2->func_slot08(1);
            }

            self->unk133c = 0;
        }

        Battle224B50Object3* target3 = self->unk1340;

        if (target3 != 0)
        {
            if (target3 != 0)
            {
                target3->func_slot08(1);
            }

            self->unk1340 = 0;
        }

        Battle224B50Object4* target4 = self->unk1344;

        if (target4 != 0)
        {
            if (target4 != 0)
            {
                target4->func_slot08(1);
            }

            self->unk1344 = 0;
        }

        Battle224B50Object5* target5 = self->unk1348;

        if (target5 != 0)
        {
            if (target5 != 0)
            {
                target5->func_slot08(1);
            }

            self->unk1348 = 0;
        }

        Battle224B50Object6* target6 = self->unk134c;

        if (target6 != 0)
        {
            if (target6 != 0)
            {
                target6->func_slot08(1);
            }

            self->unk134c = 0;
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

struct Battle224D00Object
{
    u8 unk00[0x10];
    s32 unk10;
    u8 unk14[0xC];
    s32 unk20;
    u8 unk24[0x8C];
    s32 unkb0;
    u8 unkb4[0x40];
    s32 unkf4;
    u8 unkf8[0x3C];
    u8 unk134[16];
    u8 unk144[1];
};

extern u8 D_15DC50[];
extern u8 D_15DC6C[];
extern u8 D_15DCE0[];
extern u8 func_4C8040[];

void func_00142CB0(void* object0, void* object1, s32 value2, s32 value3);

extern u8 D_15DC20[];

void func_004618F0(void* object0, s16 value1);

void func_004C48B0(void* object0, s16 value1);

void func_004C65E0(void* object0, s16 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00224D00(Battle224D00Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk10 = (s32)D_15DC50;
        self->unk20 = (s32)D_15DC6C;
        self->unkb0 = (s32)D_15DCE0;
        func_00142CB0(self->unk144, func_4C8040, 0x114, 8);

        if (&self->unkf4 != 0)
        {
            self->unkf4 = (s32)D_15DC20;
            func_004618F0(self->unk134, -1);
            func_004C48B0(&self->unkf4, 0);
        }

        func_004C65E0(self, 0);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle224DD0Object
{
    u8 unk00[0x10];
    s32 unk10;
    u8 unk14[0xC];
    s32 unk20;
    u8 unk24[0x8C];
    s32 unkb0;
    u8 unkb4[0x358];
    s32 unk40c;
    u8 unk410[0x14];
    u8 unk424[2860];
    s32 unkf50;
    u8 unkf54[0x3C];
    u8 unkf90[1];
};

extern u8 D_15DAB0[];
extern u8 D_15DACC[];
extern u8 D_15DB40[];
extern u8 D_15DB64[];
extern u8 D_175110[];

void func_004618F0(void* object0, s16 value1);

void func_004C48B0(void* object0, s16 value1);

struct Battle2252B0Object;

void* func_002252B0(Battle2252B0Object* self, s16 value);

void func_00142CB0(void* object0, void* object1, s32 value2, s32 value3);

extern u8 D_15D970[];
extern u8 D_15D98C[];
extern u8 D_15DA00[];
extern u8 D_15DA24[];

void func_00224ED0(void* object0, s16 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00224DD0(Battle224DD0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk10 = (s32)D_15DAB0;
        self->unk20 = (s32)D_15DACC;
        self->unkb0 = (s32)D_15DB40;
        self->unk40c = (s32)D_15DB64;

        if (&self->unkf50 != 0)
        {
            self->unkf50 = (s32)D_175110;
            func_004618F0(self->unkf90, -1);
            func_004C48B0(&self->unkf50, 0);
        }

        func_00142CB0(self->unk424, (void*)func_002252B0, 260, 0xB);

        if (self != 0)
        {
            self->unk10 = (s32)D_15D970;
            self->unk20 = (s32)D_15D98C;
            self->unkb0 = (s32)D_15DA00;
            self->unk40c = (s32)D_15DA24;
            func_00224ED0(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", __dt__21LibAggregateContainerFv);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", __dt__17LibAggregateFrameFv);

struct Battle225060Object
{
    s32 unk00;
    u8 unk04[0x3C];
    u8 unk40[1];
};

extern u8 D_1746A0[];

void func_004618F0(void* object0, s16 value1);

void func_004C48B0(void* object0, s16 value1);

void operator delete(void* object);

void* func_00225060(Battle225060Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_1746A0;
        func_004618F0(self->unk40, -1);
        func_004C48B0(self, 0);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle2250D0Object
{
    s32 unk00;
    u8 unk04[0x3C];
    u8 unk40[1];
};

extern u8 D_1725D0[];

void func_004618F0(void* object0, s16 value1);

void func_004C48B0(void* object0, s16 value1);

void operator delete(void* object);

void* func_002250D0(Battle2250D0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_1725D0;
        func_004618F0(self->unk40, -1);
        func_004C48B0(self, 0);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", __dt__15LibMovingWidgetFv);

struct Battle2251D0Object
{
    s32 unk00;
    u8 unk04[0x3C];
    u8 unk40[1];
};

extern u8 D_172600[];

void func_004618F0(void* object0, s16 value1);

void func_004C48B0(void* object0, s16 value1);

void operator delete(void* object);

void* func_002251D0(Battle2251D0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_172600;
        func_004618F0(self->unk40, -1);
        func_004C48B0(self, 0);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle225240Object
{
    s32 unk00;
    u8 unk04[0x3C];
    u8 unk40[1];
};

extern u8 D_172870[];

void func_004618F0(void* object0, s16 value1);

void func_004C48B0(void* object0, s16 value1);

void operator delete(void* object);

void* func_00225240(Battle225240Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_172870;
        func_004618F0(self->unk40, -1);
        func_004C48B0(self, 0);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle2252B0Object
{
    s32 unk00;
};

extern u8 D_172410[];

void func_00464A80(void* object0, s16 value1);

void operator delete(void* object);

void* func_002252B0(Battle2252B0Object* self, s16 value)
{
    if (self != 0)
    {
        if (self != 0)
        {
            self->unk00 = (s32)D_172410;
            func_00464A80(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle225320Object
{
    u8 unk00[0x10];
    s32 unk10;
    u8 unk14[0xC];
    s32 unk20;
    u8 unk24[0x8C];
    s32 unkb0;
    u8 unkb4[0x358];
    s32 unk40c;
    u8 unk410[0x14];
    u8 unk424[1104];
    u8 unk874[1120];
    s32 unkcd4;
    u8 unkcd8[0x3C];
    u8 unkd14[1];
};

extern u8 D_15E350[];
extern u8 D_15E36C[];
extern u8 D_15E3E0[];
extern u8 D_15E404[];
extern u8 D_175110[];

void func_004618F0(void* object0, s16 value1);

void func_004C48B0(void* object0, s16 value1);

struct Battle225440Object;

void* func_00225440(Battle225440Object* self, s16 value);

void func_00142CB0(void* object0, void* object1, s32 value2, s32 value3);

extern u8 func_4C8040[];
extern u8 D_15D970[];
extern u8 D_15D98C[];
extern u8 D_15DA00[];
extern u8 D_15DA24[];

void func_00224ED0(void* object0, s16 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00225320(Battle225320Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk10 = (s32)D_15E350;
        self->unk20 = (s32)D_15E36C;
        self->unkb0 = (s32)D_15E3E0;
        self->unk40c = (s32)D_15E404;

        if (&self->unkcd4 != 0)
        {
            self->unkcd4 = (s32)D_175110;
            func_004618F0(self->unkd14, -1);
            func_004C48B0(&self->unkcd4, 0);
        }

        func_00142CB0(self->unk874, (void*)func_00225440, 280, 4);
        func_00142CB0(self->unk424, func_4C8040, 0x114, 4);

        if (self != 0)
        {
            self->unk10 = (s32)D_15D970;
            self->unk20 = (s32)D_15D98C;
            self->unkb0 = (s32)D_15DA00;
            self->unk40c = (s32)D_15DA24;
            func_00224ED0(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle225440Object
{
    s32 unk00;
};

extern u8 D_178720[];

void func_004C8040(void* object0, s16 value1);

void operator delete(void* object);

void* func_00225440(Battle225440Object* self, s16 value)
{
    if (self != 0)
    {
        if (self != 0)
        {
            self->unk00 = (s32)D_178720;
            func_004C8040(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_002254B0);

struct Battle225760Object
{
    s32 unk00;
    u8 unk04[0x3C];
    u8 unk40[1];
};

extern u8 D_175110[];

void func_004618F0(void* object0, s16 value1);

void func_004C48B0(void* object0, s16 value1);

void operator delete(void* object);

void* func_00225760(Battle225760Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_175110;
        func_004618F0(self->unk40, -1);
        func_004C48B0(self, 0);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

void func_004C8040(void* object0, s16 value1);

void operator delete(void* object);

void* func_002257D0(void* self, s16 value)
{
    if (self != 0)
    {
        func_004C8040(self, -1);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle225830Object
{
    u8 unk00[0x10];
    s32 unk10;
    u8 unk14[0xC];
    s32 unk20;
    u8 unk24[0x8C];
    s32 unkb0;
    u8 unkb4[0x358];
    s32 unk40c;
    u8 unk410[0x14];
    u8 unk424[4320];
    s32 unk1504;
    u8 unk1508[0x3C];
    u8 unk1544[20];
    s32 unk1558;
    u8 unk155c[0x3C];
    u8 unk1598[140];
    u8 unk1624[1];
};

extern u8 D_15DD10[];
extern u8 D_15DD2C[];
extern u8 D_15DDA0[];
extern u8 D_15DDC4[];

void func_00142CB0(void* object0, void* object1, s32 value2, s32 value3);

extern u8 D_175110[];

void func_004618F0(void* object0, s16 value1);

void func_004C48B0(void* object0, s16 value1);

extern u8 D_172600[];
struct Battle225980Object;

void* func_00225980(Battle225980Object* self, s16 value);

extern u8 D_15D970[];
extern u8 D_15D98C[];
extern u8 D_15DA00[];
extern u8 D_15DA24[];

void func_00224ED0(void* object0, s16 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00225830(Battle225830Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk10 = (s32)D_15DD10;
        self->unk20 = (s32)D_15DD2C;
        self->unkb0 = (s32)D_15DDA0;
        self->unk40c = (s32)D_15DDC4;
        func_00142CB0(self->unk1624, (void*)func_00225760, 0xCC, 2);

        if (&self->unk1558 != 0)
        {
            self->unk1558 = (s32)D_175110;
            func_004618F0(self->unk1598, -1);
            func_004C48B0(&self->unk1558, 0);
        }

        if (&self->unk1504 != 0)
        {
            self->unk1504 = (s32)D_172600;
            func_004618F0(self->unk1544, -1);
            func_004C48B0(&self->unk1504, 0);
        }

        func_00142CB0(self->unk424, (void*)func_00225980, 540, 8);

        if (self != 0)
        {
            self->unk10 = (s32)D_15D970;
            self->unk20 = (s32)D_15D98C;
            self->unkb0 = (s32)D_15DA00;
            self->unk40c = (s32)D_15DA24;
            func_00224ED0(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle225980Object
{
    s32 unk00;
    u8 unk04[0x110];
    s32 unk114;
};

extern u8 D_174F20[];

void func_00464A80(void* object0, s16 value1);

extern u8 D_178720[];

void func_004C8040(void* object0, s16 value1);

void operator delete(void* object);

void* func_00225980(Battle225980Object* self, s16 value)
{
    if (self != 0)
    {
        void* state = &self->unk114;

        if (state != 0)
        {
            self->unk114 = (s32)D_174F20;
            func_00464A80(state, 0);
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_178720;
            func_004C8040(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle225A10Object
{
    s32 unk00;
    u8 unk04[0x8C];
    s32 unk90;
    u8 unk94[0x1C];
    u8 unkb0[1];
};

extern u8 D_15DB90[];
extern u8 D_15DC04[];

void func_004618F0(void* object0, s16 value1);

extern u8 D_174610[];
extern u8 D_174684[];
struct Battle211850Object;

void* func_00211850(Battle211850Object* self, s16 value);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00225A10(Battle225A10Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15DB90;
        self->unk90 = (s32)D_15DC04;
        func_004618F0(self->unkb0, -1);

        if (self != 0)
        {
            self->unk00 = (s32)D_174610;
            self->unk90 = (s32)D_174684;
            func_00211850((Battle211850Object*)self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_00225AB0);

struct Battle226190Object
{
    s32 unk00;
    u8 unk04[0x3C];
    u8 unk40[1];
};

extern u8 D_15DC20[];

void func_004618F0(void* object0, s16 value1);

void func_004C48B0(void* object0, s16 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00226190(Battle226190Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15DC20;
        func_004618F0(self->unk40, -1);
        func_004C48B0(self, 0);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle226200Object
{
    u8 unk00[0x10];
    s32 unk10;
    u8 unk14[0xC];
    s32 unk20;
    u8 unk24[0x8C];
    s32 unkb0;
    u8 unkb4[0x3C];
    u8 unkf0[796];
    s32 unk40c;
};

extern u8 D_15D970[];
extern u8 D_15D98C[];
extern u8 D_15DA00[];
extern u8 D_15DA24[];
extern u8 D_15D8A0[];
extern u8 D_15D8BC[];
extern u8 D_15D930[];
extern u8 D_15D954[];

void func_002262D0(void* object0, s16 value1);

void func_004C65E0(void* object0, s16 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00226200(Battle226200Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk10 = (s32)D_15D970;
        self->unk20 = (s32)D_15D98C;
        self->unkb0 = (s32)D_15DA00;
        self->unk40c = (s32)D_15DA24;

        if (self != 0)
        {
            self->unk10 = (s32)D_15D8A0;
            self->unk20 = (s32)D_15D8BC;
            self->unkb0 = (s32)D_15D930;
            self->unk40c = (s32)D_15D954;
            func_002262D0(self->unkf0, 0);
            func_004C65E0(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", __dt__18LibWidgetAggregateFv);

void* func_002264B0(void* receiver)
{
    func_464B10(receiver);
    *(void**)receiver = D_172410;
    ((u8*)receiver)[0x38] = 15;
    return receiver;
}

#pragma push
#pragma optimization_level 4
/** @brief Destroy the widget. */
LibItemCodeWidget::~LibItemCodeWidget()
{
}
#pragma pop

struct Battle226550Object
{
    s32 unk00;
    u8 unk04[0x34];
    s8 unk38;
};

void func_00464B10(void* object0);

extern u8 D_178750[];
extern u8 D_178720[];

void* func_00226550(Battle226550Object* self)
{
    func_00464B10(self);
    self->unk00 = (s32)D_178750;
    self->unk38 = 0xB;
    lib_text_init_rectangle((LibTextWidget*)self, 0.0f, 0.0f, 0.0f, 0.0f);
    self->unk00 = (s32)D_178720;
    return self;
}

struct Battle2265B0Object
{
    s32 unk00;
};

extern u8 D_178720[];

void func_004C8040(void* object0, s16 value1);

void operator delete(void* object);

void* func_002265B0(Battle2265B0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_178720;
        func_004C8040(self, 0);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle226610Object
{
    s32 unk00;
    u8 unk04[0x34];
    s8 unk38;
};

void func_00464B10(void* object0);

extern u8 D_178750[];

void* func_00226610(Battle226610Object* self)
{
    func_00464B10(self);
    self->unk00 = (s32)D_178750;
    self->unk38 = 0xB;
    lib_text_init_rectangle((LibTextWidget*)self, 0.0f, 0.0f, 0.0f, 0.0f);
    return self;
}

void* func_00226670(void* object)
{
    func_4C4960(object);
    *(void**)object = D_172870;
    *(u32*)((u8*)object + 0x40) = 0;
    *((u8*)object + 0x38) = 6;
    return object;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", __ct__15LibMovingWidgetFv);

struct Battle226720Object
{
    u8 unk00[0x38];
    s32 unk38;
};

extern u8 D_15D860[];

void func_004618F0(void* object0, s16 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00226720(Battle226720Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk38 = (s32)D_15D860;
        func_004618F0(self, -1);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", __ct__17LibAggregateFrameFv);

struct Battle2267F0Object
{
    s32 unk00;
    u8 unk04[0x34];
    s8 unk38;
};

void func_00464B10(void* object0);

extern u8 D_178750[];

void* func_002267F0(Battle2267F0Object* self)
{
    func_00464B10(self);
    self->unk00 = (s32)D_178750;
    self->unk38 = 0xB;
    lib_text_init_rectangle((LibTextWidget*)self, 0.0f, 0.0f, 0.0f, 0.0f);
    return self;
}

struct Battle226850Object
{
    u8 unk00[0x10];
    s32 unk10;
    u8 unk14[0xC];
    s32 unk20;
    u8 unk24[0x68];
    s16 unk8c;
    u8 unk8e[0x22];
    s32 unkb0;
    u8 unkb4[0x1C];
    s32 unkd0;
};

void func_004CA050(void* object0);

void func_0044B2D0(void* object0);

extern u8 D_178660[];
extern u8 D_17867C[];
extern u8 D_1786F0[];

void* func_00226850(Battle226850Object* self)
{
    func_004CA050(self);
    func_0044B2D0(&self->unk20);
    self->unk10 = (s32)D_178660;
    self->unk20 = (s32)D_17867C;
    self->unkb0 = (s32)D_1786F0;
    self->unkd0 = 0;
    self->unk8c = 0x6FF1;
    return self;
}

struct Battle2268B0Object
{
    s32 unk00;
    u8 unk04[0x34];
    s8 unk38;
    u8 unk39[0x7];
    s32 unk40;
    u8 unk44[0xC];
    u8 unk50[1];
};

void func_004C4960(void* object0);

extern u8 D_175110[];

void* func_002268B0(Battle2268B0Object* self)
{
    func_004C4960(self);
    self->unk00 = (s32)D_175110;
    self->unk40 = 0;
    ((LibImageAnimation*)self->unk50)->lib_draw_state_init();
    self->unk38 = 7;
    return self;
}

void* func_00226900(void* object)
{
    func_4C4960(object);
    *(void**)object = D_172600;
    *(u32*)((u8*)object + 0x40) = 0;
    *((u8*)object + 0x38) = 5;
    return object;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_00226940);

struct Battle2269D0Object
{
    u8 unk00[0x10];
    s32 unk10;
    u8 unk14[0xC];
    s32 unk20;
    u8 unk24[0x8C];
    s32 unkb0;
    u8 unkb4[0x3C];
    u8 unkf0[796];
    s32 unk40c;
    s32 unk410;
};

void* func_00226850(Battle226850Object* self);

void func_00226A70(void* object0);

extern u8 D_15D8A0[];

extern u8 D_15D8BC[];
extern u8 D_15D930[];
extern u8 D_15D954[];
extern u8 D_15D970[];
extern u8 D_15D98C[];
extern u8 D_15DA00[];
extern u8 D_15DA24[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002269D0(Battle2269D0Object* self)
{
    func_00226850((Battle226850Object*)self);
    func_00226A70(self->unkf0);
    self->unk10 = (s32)D_15D8A0;
    self->unk20 = (s32)D_15D8BC;
    self->unkb0 = (s32)D_15D930;
    self->unk40c = (s32)D_15D954;
    self->unk10 = (s32)D_15D970;
    self->unk20 = (s32)D_15D98C;
    self->unkb0 = (s32)D_15DA00;
    self->unk40c = (s32)D_15DA24;
    self->unk410 = 0;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_00226A70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_00226C00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_00226F00);

/** Store the byte at receiver offset 0x3D. */
void func_00227330(void* object, u8 value)
{
    ByteSetterOwnertext_0021D990* receiver = (ByteSetterOwnertext_0021D990*)object;
    receiver->unk3d = value;
}

struct Battle227340Object
{
    u8 unk00[0x50];
    float unk50;
    float unk54;
    u8 unk58[0x1D];
    s8 unk75;
};

void func_00227340(Battle227340Object* self, float amount, float amount2)
{
    self->unk50 = amount;
    self->unk54 = amount2;
    self->unk75 = 1;
}

const float* func_00227360(const void* object)
{
    return (const float*)((const u8*)object + 0x20);
}

struct Battle227370Object2
{
    float unk00;
    float unk04;
};

struct Battle227370Object
{
    u8 unk00[0x40];
    float unk40;
    float unk44;
    u8 unk48[0x288];
    float unk2d0;
    float unk2d4;
};

void func_00227370(Battle227370Object* self, Battle227370Object2* object)
{
    object->unk00 = self->unk40 + self->unk2d0;
    object->unk04 = self->unk44 + self->unk2d4;
}

struct Battle2273A0Object
{
    s32 unk00;
    s32 unk04;
};

void* func_002273A0(Battle2273A0Object* self)
{
    self->unk04 = 0;
    self->unk00 = 0;
    return self;
}

struct Battle2273B0Object
{
    u8 unk00[0x2BC];
    s8 unk2bc;
    u8 unk2bd[0x33];
    float unk2f0;
};

void func_002273B0(Battle2273B0Object* self, float amount)
{
    self->unk2f0 = amount;
    self->unk2bc = 1;
}

struct Battle2273C0Object3
{
    u8 unk00[0x104];
};

struct Battle2273C0Object2
{
    Battle2273C0Object3 unk00[3];
    u8 unk30c[0xF6];
    s8 unk402;
};

struct Battle2273C0Object
{
    u8 unk00[0x524];
    float unk524;
};

float func_002273C0(Battle2273C0Object2* self)
{
    Battle2273C0Object* target = (Battle2273C0Object*)&self->unk00[self->unk402];
    return target->unk524;
}

struct Battle2273E0Object
{
    u8 unk00[0x1C];
    float unk1c;
    u8 unk20[0x1C];
    s8 unk3c;
    u8 unk3d[0xE3];
    float unk120;
    u8 unk124[0x1C];
    s8 unk140;
    u8 unk141[0xE3];
    float unk224;
    u8 unk228[0x1C];
    s8 unk244;
    u8 unk245[0xE3];
    float unk328;
    u8 unk32c[0x1C];
    s8 unk348;
    u8 unk349[0xE3];
    float unk42c;
    u8 unk430[0x1C];
    s8 unk44c;
    u8 unk44d[0xC7];
};

void func_002273E0(s32 value, float amount)
{
    Battle2273E0Object* target = (Battle2273E0Object*)(value + 0x424);
    s32 state = 0;
    float scale2 = 16.0f + amount;

    do
    {
        state += 5;
        target->unk1c = scale2;
        float scale = scale2;
        scale += 27.0f;
        target->unk3c = 1;
        target->unk120 = scale;
        scale2 = scale;
        scale2 += 27.0f;
        target->unk140 = 1;
        target->unk224 = scale2;
        scale2 += 27.0f;
        target->unk244 = 1;
        target->unk328 = scale2;
        scale2 += 27.0f;
        target->unk348 = 1;
        target->unk42c = scale2;
        scale2 += 27.0f;
        target->unk44c = 1;
        target++;
    } while (state < 6);

    target->unk1c = scale2;
    target->unk3c = 1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_00227460);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_00227580);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_00227840);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_00227A40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_00227B70);

struct Battle227C70Object3;

struct Battle227C70Object2
{
    u8 unk00[0x12C];
    float unk12c;
    u8 unk130[0x4];
    Battle227C70Object3* unk134;
    float unk138;
    float unk13c;
    u8 unk140[0x10];
    s32 unk150;
    s32 unk154;
    float unk158;
    u8 unk15c[0xD];
    s8 unk169;
};

struct Battle227C70Object
{
    u8 unk00[0x5EC];
    float unk5ec;
};

struct Battle227C70Object3
{
    s32 unk00;
};

void func_00227C70(Battle227C70Object2* value)
{
    if (value->unk154 == 0)
    {
        value->unk138 = 0.0f;
        value->unk158 = value->unk12c;
        value->unk154++;
    }

    float scale2 = 1.68f + value->unk138;
    value->unk138 = scale2;
    float value12c = value->unk12c;
    value12c -= scale2 * ((Battle227C70Object*)g_field_runtime)->unk5ec;
    value->unk12c = value12c;
    float scale = 128.0f * (1.0f - ee_abs(value12c - value->unk158) / 128.0f);
    value->unk13c = scale;

    if (scale <= 0.0f)
    {
        value->unk169 = 0;
        value->unk150 = 0;
        value->unk134->unk00++;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_00227D40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_00227E70);

struct Battle228320Object4
{
    u8 unk00[0xC0];
    u8 unkc0[2192];
    u32 unk950;
    s32 unk954;
    u8 unk958[0x4];
    s32 unk95c;
    u8 unk960[0x20];
    u32 unk980;
};

struct Battle228320Object
{
    u8 unk00[0x140];
    s32 unk140;
    s32 unk144;
    u8 unk148[0x8];
    s32 unk150;
    s32 unk154;
    s32 unk158;
    s32 unk15c;
    s32 unk160;
    s32 unk164;
    u8 unk168[0x4];
};

struct Battle228320Object2
{
    u8 unk00[0x140];
    s32 unk140;
    s32 unk144;
    u8 unk148[0x8];
    s32 unk150;
    s32 unk154;
    s32 unk158;
    s32 unk15c;
    s32 unk160;
    s32 unk164;
    u8 unk168[0x4];
};

struct Battle228320Object3
{
    u8 unk00[0x140];
    s32 unk140;
    s32 unk144;
    u8 unk148[0x8];
    s32 unk150;
    s32 unk154;
    s32 unk158;
    s32 unk15c;
    s32 unk160;
    s32 unk164;
    u8 unk168[0x4];
};

void func_00228780(void* object0);

void func_00228640();

void func_00228530();

void func_00227840(void* object0);

void func_00228320(Battle228320Object4* self)
{
    switch (self->unk950)
    {
        case 1:
            func_00228780(self);
            break;
        case 2:
            func_00228640();
            break;
        case 3:
            func_00228530();
            break;
        case 4:
            Battle228320Object* target = (Battle228320Object*)self->unkc0;

            if (self->unk954 == 0)
            {
                s32 state2 = 0;

                do
                {
                    target->unk150 = 1;
                    target->unk154 = 0;
                    state2++;
                    target->unk140 = 0;
                    target->unk144 = 0;
                    target->unk158 = 0;
                    target->unk160 = 0;
                    target->unk15c = 0;
                    target->unk164 = 0;
                    target++;
                } while (state2 < 6);

                self->unk954++;
            }
            else if (self->unk95c == 6)
            {
                self->unk950 = 0;
            }

            break;
        case 5:
            Battle228320Object2* target2 = (Battle228320Object2*)self->unkc0;

            if (self->unk954 == 0)
            {
                s32 state3 = 0;

                do
                {
                    target2->unk150 = 2;
                    target2->unk154 = 0;
                    state3++;
                    target2->unk140 = 0;
                    target2->unk144 = 0;
                    target2->unk158 = 0;
                    target2->unk160 = 0;
                    target2->unk15c = 0;
                    target2->unk164 = 0;
                    target2++;
                } while (state3 < 6);

                self->unk954++;
            }
            else if (self->unk95c == 6)
            {
                self->unk950 = 0;
            }

            break;
        case 6:
            if (self->unk954 == 0)
            {
                u32 state6 = self->unk980;
                Battle228320Object3* target3 = (Battle228320Object3*)self->unkc0;
                s32 state4 = 0;

                do
                {
                    target3->unk150 = 6;
                    target3->unk154 = 0;
                    s32 state = state6 & 1;
                    target3->unk140 = 0;
                    state4++;
                    target3->unk144 = 0;
                    target3->unk158 = 0;
                    state6 >>= 1;
                    target3->unk160 = 0;
                    target3->unk15c = 0;
                    target3->unk164 = 0;
                    target3->unk160 = state;
                    target3++;
                } while (state4 < 6);

                self->unk954++;
            }
            else if (self->unk95c == 6)
            {
                self->unk950 = 0;
            }

            break;
    }

    void* state7 = self->unkc0;
    s32 state5 = 0;

    do
    {
        func_00227840(state7);
        state5++;
        state7 = (u8*)state7 + 0x16C;
    } while (state5 < 6);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_00228530);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_00228640);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_00228780);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_002288E0);

void func_00228A90(void* object)
{
    func_4D00B0(object);
}

struct N54Owner64_0021D990 { u8 pad00[0x64]; u8 active; };

void func_00228AB0(N54Owner64_0021D990* object)
{
    object->active = 1;
    void* adjusted = object;

    if (object != 0)
    {
        adjusted = (u8*)adjusted + 0x90;
    }

    func_461830((u8*)object + 0xB0, adjusted);
}

struct Battle228AF0Object
{
    u8 unk00[0x63];
    s8 unk63;
};

void func_00228320(Battle228320Object4* self);

s32 func_002288E0(void* object0);

void func_00228AF0(Battle228AF0Object* self, s32 value, s32 value2, s32 value3)
{
    if (value != 0)
    {
        if (value2 != 0)
        {
            func_00228320((Battle228320Object4*)self);
        }

        if (value3 != 0 && func_002288E0(self) != 0)
        {
            self->unk63 = 1;
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_00228B60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_00228CA0);

struct Battle228F40Object3
{
    u16 unk00;
    u16 unk02;
    u16 unk04;
    u16 unk06;
    u16 unk08;
    u16 unk0a;
    u16 unk0c;
    u16 unk0e;
};

struct Battle228F40Object2
{
    u8 unk00[0xCB];
    u8 unkcb;
    u8 unkcc[0x918];
    float unk9e4;
    float unk9e8;
    float unk9ec;
    u16 unk9f0;
    u16 unk9f2;
    u16 unk9f4;
    u16 unk9f6;
    u16 unk9f8;
    u16 unk9fa;
    u16 unk9fc;
    u16 unk9fe;
    s8 unka00;
};

struct Battle228F40Object
{
    u8 unk00[0x5EC];
    float unk5ec;
};

void func_00228F40(Battle228F40Object2* self, Battle228F40Object3* object, float amount, float amount2, float amount3)
{
    if (object->unk00 > 0 && self->unkcb == 0)
    {
        self->unk9ec += ((Battle228F40Object*)g_field_runtime)->unk5ec;

        if (!(self->unk9ec < amount3))
        {
            self->unk9e4 = amount;
            self->unk9e8 = amount2;
            self->unk9f0 = object->unk00;
            self->unk9f2 = object->unk02;
            self->unk9f4 = object->unk04;
            self->unk9f6 = object->unk06;
            self->unk9f8 = object->unk08;
            self->unk9fa = object->unk0a;
            self->unk9fc = object->unk0c;
            self->unk9fe = object->unk0e;
            self->unka00 = 1;
            self->unkcb = 1;
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_00228FD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_00229210);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_00229380);

struct Battle229960Object3
{
    u8 unk00[0x21C];
};

struct Battle229960Object2
{
    u8 unk00[0x402];
    s8 unk402;
    u8 unk403[0x235];
    Battle229960Object3 unk638[1];
};

struct Battle229960Object
{
    float unk00;
};

float func_00229960(Battle229960Object2* self)
{
    Battle229960Object* target = (Battle229960Object*)&self->unk638[self->unk402];
    return target->unk00;
}

struct Battle229990Object2
{
    u8 unk00[0x424];
    u8 unk424[4344];
    float unk151c;
    float unk1520;
    float unk1524;
    u8 unk1528[0x18];
    s8 unk1540;
    s8 unk1541;
};

struct Battle229990Object
{
    u8 unk00[0x18];
    float unk18;
    float unk1c;
    u8 unk20[0x1C];
    s8 unk3c;
    u8 unk3d[0xEF];
    float unk12c;
    float unk130;
    u8 unk134[0x1C];
    s8 unk150;
    u8 unk151[0xC3];
    float unk214;
    u8 unk218[0x2];
    u8 unk21a;
    u8 unk21b[0x1];
};

void func_00229990(Battle229990Object2* self, float amount)
{
    self->unk1541 = 0;
    Battle229990Object* target = (Battle229990Object*)self->unk424;
    s32 state2 = 0;
    float scale3 = 24.0f + amount;

    do
    {
        s32 state = 0;
        float scale2 = 36.0f;
        float scale = 24.0f;

        do
        {
            target->unk18 = scale2;
            target->unk1c = scale3;
            target->unk3c = 1;
            target->unk12c = scale;
            target->unk130 = scale3;
            target->unk150 = 1;

            if (target->unk21a != 0)
            {
                self->unk1541 = 1;
                self->unk151c = scale2;
                self->unk1520 = scale3;
                self->unk1540 = 1;
                self->unk1524 = target->unk214;
                self->unk1540 = 1;
            }

            state++;
            scale2 += 287.0f;
            target++;
            scale += 287.0f;
        } while (state < 2);

        state2++;
        scale3 += 27.0f;
    } while (state2 < 4);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_00229A50);

struct Battle229BB0Object
{
    u8 unk00[0x1BD];
    s8 unk1bd;
    u8 unk1be[0x53];
    s8 unk211;
    u8 unk212[0x53];
    s8 unk265;
    u8 unk266[0x127];
    s8 unk38d;
    u8 unk38e[0xD3];
    s8 unk461;
    u8 unk462[0x113];
    s8 unk575;
    u8 unk576[0x107];
    s8 unk67d;
    u8 unk67e[0x113];
    s8 unk791;
    u8 unk792[0x107];
    s8 unk899;
    u8 unk89a[0x113];
    s8 unk9ad;
    u8 unk9ae[0x107];
    s8 unkab5;
    u8 unkab6[0x113];
    s8 unkbc9;
    u8 unkbca[0x107];
    s8 unkcd1;
    u8 unkcd2[0x113];
    s8 unkde5;
    u8 unkde6[0x107];
    s8 unkeed;
    u8 unkeee[0x113];
    s8 unk1001;
    u8 unk1002[0x107];
    s8 unk1109;
    u8 unk110a[0x113];
    s8 unk121d;
    u8 unk121e[0x107];
    s8 unk1325;
    u8 unk1326[0x113];
    s8 unk1439;
    u8 unk143a[0x107];
    s8 unk1541;
    u8 unk1542[0x53];
    s8 unk1595;
    u8 unk1596[0xCB];
    s8 unk1661;
    u8 unk1662[0xCB];
    s8 unk172d;
    u8 unk172e[0x9F];
    u8 unk17cd;
};

void func_00229BB0(Battle229BB0Object* self, s32 value)
{
    self->unk461 = value;
    self->unk575 = value;
    self->unk67d = value;
    self->unk791 = value;
    self->unk899 = value;
    self->unk9ad = value;
    self->unkab5 = value;
    self->unkbc9 = value;
    self->unkcd1 = value;
    self->unkde5 = value;
    self->unkeed = value;
    self->unk1001 = value;
    self->unk1109 = value;
    self->unk121d = value;
    self->unk1325 = value;
    self->unk1439 = value;
    self->unk1bd = value;
    self->unk211 = value;
    self->unk1541 = value;
    self->unk38d = value;
    self->unk265 = value;
    self->unk1595 = value;

    if (value == 0 || self->unk17cd != 0)
    {
        self->unk1661 = value;
        self->unk172d = value;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_00229C30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_0022A030);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_0022A9D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_0022AC90);

struct Battle22AE30Object2
{
    u8 unk00[0xF4];
    u8 unkf4[2165];
    s8 unk969;
    u8 unk96a[0xCB];
    s8 unka35;
    u8 unka36[0xCB];
    s8 unkb01;
    u8 unkb02[0xCB];
    s8 unkbcd;
    u8 unkbce[0x7B];
    s8 unkc49;
    u8 unkc4a[0x982];
    s32 unk15cc;
};

struct Battle22AE30Object
{
    u8 unk00[0x3D];
    s8 unk3d;
    u8 unk3e[0xDA];
};

void func_0022AE30(Battle22AE30Object2* self, s8 value)
{
    Battle22AE30Object* target = (Battle22AE30Object*)self->unkf4;
    s32 state = 0;

    if (0 < self->unk15cc)
    {
        do
        {
            target->unk3d = value;
            state++;
            target++;
        } while (state < self->unk15cc);
    }

    self->unka35 = value;
    self->unkb01 = value;
    self->unk969 = value;
    self->unkbcd = value;
    self->unkc49 = value;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_0022AE80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_0022B230);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_0022B6A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_0022B8A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_0022BA60);

void* func_0022BFD0(void* self)
{
    ((LibImageAnimation*)self)->lib_draw_state_init();
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_0022C000);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_0022C360);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_0022C5E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_0022C790);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_0022CAD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0021D990", func_0022CC10);

struct Battle22D7E0Object
{
    s32 unk00;
    u8 unk04[0x3C];
    u8 unk40[16];
    s32 unk50;
};

extern u8 D_15E200[];
extern u8 D_15E230[];

void operator delete[](void* object);

void func_004618F0(void* object0, s16 value1);

void func_004C48B0(void* object0, s16 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0022D7E0(Battle22D7E0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15E200;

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
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle22D890Object
{
    s32 unk00;
    u8 unk04[0x3C];
    u8 unk40[16];
    s32 unk50;
};

extern u8 D_15E1D0[];
extern u8 D_15E230[];

void operator delete[](void* object);

void func_004618F0(void* object0, s16 value1);

void func_004C48B0(void* object0, s16 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0022D890(Battle22D890Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15E1D0;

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
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle22D940Object
{
    s32 unk00;
    u8 unk04[0x3C];
    u8 unk40[1];
};

extern u8 D_15E320[];

void func_004618F0(void* object0, s16 value1);

void func_004C48B0(void* object0, s16 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0022D940(Battle22D940Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15E320;
        func_004618F0(self->unk40, -1);
        func_004C48B0(self, 0);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

