#include "include_asm.h"
#include "overlays/3454-00/text_0022D9B0.h"

extern void func_4C4960(void* object);

extern u8 D_1746A0[];

typedef struct HalfwordSetterOwnertext_0022D9B0
{
    u8 unk00[0x6C];
    u16 unk6c;
} HalfwordSetterOwnertext_0022D9B0;

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0022D9B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0022DA00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0022DA50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0022DAB0);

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0022EEF0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0022EF50);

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0022F120);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0022F190);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0022F1F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0022F300);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0022F460);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0022F5E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0022F680);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0022F720);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0022F9C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0022FC60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0022FDD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_00230080);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_002301D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_00230410);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_00230440);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_00230540);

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_00234420);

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0023C530);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0023C590);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0023CE70);
