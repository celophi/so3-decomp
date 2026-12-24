#include "include_asm.h"
#include "overlays/3454-00/text_001FD660.h"
#include "main/dma_queue.h"
#include "main/packet.h"
#include "overlays/3454-00/battle_data.h"

typedef struct ConstantByteSetterOwnertext_001FD660
{
    u8 unk00[0x12E];
    u8 unk12e;
} ConstantByteSetterOwnertext_001FD660;

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_001FD660);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_001FD960);

struct Battle1FDF60Object
{
    u8 unk00[0x120];
    s32 unk120;
    u8 unk124[0x30];
    s8 unk154;
};

void func_001FDF60(Battle1FDF60Object* self, s32 value)
{
    if (D_1B6468->unk2c_bits.bit7 == 0)
    {
        self->unk120 += value;
        self->unk154 = 1;
    }
}

struct Battle1FDFA0Object
{
    u8 unk00[0x120];
    s32 unk120;
};

void func_001FDFA0(Battle1FDFA0Object* self, s32 value)
{
    if (D_1B6468->unk2c_bits.bit7 == 0)
    {
        self->unk120 += value;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_001FDFD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_001FE120);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_001FE6F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_001FEB00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_001FEC50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_001FECC0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_001FED80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_001FEE00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_001FEF40);

struct Battle1FF030Object
{
    u8 unk00[0x64];
    s8 unk64;
    u8 unk65[0x5B];
    u8 unkc0;
    u8 unkc1[0x13];
    s32 unkd4[2];
    s32 unkdc[1];
};

void func_001FF030(Battle1FF030Object* self)
{
    self->unk64 = 1;
    *(s32*)0x10009020 = self->unkd4[self->unkc0];
    *(s32*)0x10009010 = self->unkdc[self->unkc0];
    *(s32*)0x1000E010 = 2;
    *(s32*)0x10009000 = 0x101;
}

void func_4D00B0(void* object);

void func_001FF090(void* object) { func_4D00B0(object); }

void func_001FF0B0(s32 value)
{
    s32 state = value;

    if (value != 0)
    {
        state += 0xD0;
    }

    resident_dma_queue_push((ResidentDmaQueue*)g_vif1_dma_queue, (DmaSubmission*)state);
}

struct Battle1FF0E0Object2;

struct Battle1FF0E0Object
{
    u8 unk00[0xBF];
    u8 unkbf;
    u8 unkc0[0x14];
    s32 unkd4[2];
    s32 unkdc[2];
    Battle1FF0E0Object2* unke4;
};

struct Battle1FF0E0Object2
{
    s32 unk00;
};

void func_001FF0E0(Battle1FF0E0Object* self, s32 value)
{
    s32 result = resident_packet_end_unmask_path3((ResidentPacket*)value);
    self->unke4->unk00 = (result - 2) | 0x51000000;
    self->unkd4[self->unkbf] = result;
    self->unkdc[self->unkbf] = resident_packet_get_address((void*)value);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_001FF150);

void func_001FF1C0(void* object) { func_4D00B0(object); }

struct Battle1FF1E0Object
{
    u8 unk00[0x64];
    s8 unk64;
    u8 unk65[0x2B];
    s32 unk90[12];
    u8 unkc0;
    u8 unkc1[0xF];
};

void func_001FF1E0(Battle1FF1E0Object* self)
{
    Battle1FF1E0Object* target = self;
    self->unk64 = 1;

    if (self != 0)
    {
        target++;
    }

    resident_packet_submit((ResidentPacket*)self->unk90[self->unkc0], (void*)target);
}

struct Battle1FF220Object
{
    s32 unk00;
    u8 unk04[0x61];
    s8 unk65;
    u8 unk66[0x6A];
    s32 unkd0;
};

void func_001FEF40(void* object0);
extern u8 D_15BCA0[];

extern u8 D_15C470[];
extern u8 D_15C4EC[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_001FF220(Battle1FF220Object* self)
{
    func_001FEF40(self);
    self->unkd0 = (s32)D_15BCA0;
    self->unk00 = (s32)D_15C470;
    self->unkd0 = (s32)D_15C4EC;
    self->unk65 = 1;
    return self;
}

struct Battle1FF280Object
{
    u8 unk00[0xF0];
    s32 unkf0[78];
    s32 unk228[1];
};

void func_001FF280(Battle1FF280Object* self, void* object)
{
    for (s32 i = 0; i < 3; i++)
    {
        if (self->unkf0[i] == (s32)object)
        {
            self->unk228[i] = 30;
            return;
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_001FF2D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_001FF940);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_00200120);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_002007A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_00200C90);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_002017B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_002024B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_00203B70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_00204370);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_002045B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_00204CA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_00204FA0);

struct Battle205B40Object
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
};

extern u8 D_15C500[];
extern u8 D_15C57C[];
extern u8 D_15C3D0[];
extern u8 D_15C44C[];

void func_001FEE00(void* object0, s32 value1);
void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00205B40(Battle205B40Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15C500;
        self->unkd0 = (s32)D_15C57C;

        if (self != 0)
        {
            self->unk00 = (s32)D_15C3D0;
            self->unkd0 = (s32)D_15C44C;
            func_001FEE00(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_00205BD0);

struct Battle2061C0Object
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
};

extern u8 D_15C3D0[];
extern u8 D_15C44C[];

void func_001FEE00(void* object0, s32 value1);
void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002061C0(Battle2061C0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15C3D0;
        self->unkd0 = (s32)D_15C44C;
        func_001FEE00(self, 0);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_00206230);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_00206CB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_00206EE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_00207100);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_002080C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_00208200);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_00208630);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_002087D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_002089F0);

/** Store 0x1 at receiver offset 0x12E. */
void func_00208EA0(void* object)
{
    ConstantByteSetterOwnertext_001FD660* receiver = (ConstantByteSetterOwnertext_001FD660*)object;
    receiver->unk12e = 0x1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_00208EB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_00209260);

struct Battle2094F0Object
{
    s32 unk00;
    u8 unk04[0x61];
    s8 unk65;
    u8 unk66[0x6];
    s16 unk6c;
    u8 unk6e[0x4A];
    float unkb8;
    u8 unkbc[0x14];
    s32 unkd0;
    u8 unkd4[0xC];
    s8 unke0;
    s8 unke1;
    s8 unke2;
    s8 unke3;
    u8 unke4[0x44];
    s32 unk128;
};

void func_001FEF40(void* object0);
extern u8 D_15BCA0[];

extern u8 D_15C470[];
extern u8 D_15C4EC[];
extern u8 D_15C6C0[];
extern u8 D_15C73C[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002094F0(Battle2094F0Object* self)
{
    func_001FEF40(self);
    self->unkd0 = (s32)D_15BCA0;
    self->unk00 = (s32)D_15C470;
    self->unkd0 = (s32)D_15C4EC;
    self->unk65 = 1;
    self->unk00 = (s32)D_15C6C0;
    self->unkd0 = (s32)D_15C73C;
    self->unk6c = 0x400C;
    self->unke0 = 0;
    self->unke1 = 0;
    self->unke2 = 0;
    self->unke3 = 0;
    self->unkb8 = 1.0f;
    self->unk128 = -1;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_00209590);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_00209D40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_0020B1D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_0020B6C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_0020BC20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_0020C950);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_0020CBC0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001FD660", func_0020D4E0);

