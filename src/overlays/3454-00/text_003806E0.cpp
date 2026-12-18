#include "include_asm.h"
#include "overlays/3454-00/text_003806E0.h"

extern void func_003B24E0(void* object);

extern s32 func_003B31B0(void* object, s32 arg2, s32 arg3);

extern void func_003B41F0(void* object);

typedef struct ConstantByteSetterOwnertext_003806E0
{
    u8 unk00[0x1AC];
    u8 unk1ac;
} ConstantByteSetterOwnertext_003806E0;

typedef struct NestedWordResultOwnertext_003806E0
{
    u8 unk00[0x50];
    u32 unk50;
    u8 unk54[0x40C];
    u32 unk460;
    u32 unk464;
    u8 unk468[0x2C];
    u32 unk494;
} NestedWordResultOwnertext_003806E0;

extern u32 func_473390(u32 value, const void* data);

extern u32 func_4737E0(u32 value, const void* data);

extern u32 func_473040(u32 value, const void* data);

extern const u8 D_3E3FE8[];
extern const u8 D_3E3FF8[];
extern const u8 D_3E41A8[];

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_003806E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00380700);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_003808A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00380960);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00380BC0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00380D70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00380E40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00380EC0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00381020);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00381180);

void func_00381280(void* object)
{
    NestedWordResultOwnertext_003806E0* receiver = (NestedWordResultOwnertext_003806E0*)object;
    receiver->unk460 = func_473390(receiver->unk50, D_3E3FE8);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_003812C0);

s32 func_00381420(void* object, s32 arg2, s32 arg3)
{
    return (u8)func_003B31B0(object, arg2, arg3) != 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00381450);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_003814F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00381710);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_003818D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00381A50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00381BA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00381C40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00381CA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00381D40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00381F30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_003820F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00382220);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_003822C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00382490);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00382610);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00382A30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00382A50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00382C20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00382CD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00382D70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00382DB0);

void func_00382E30(void* object)
{
    NestedWordResultOwnertext_003806E0* receiver = (NestedWordResultOwnertext_003806E0*)object;
    receiver->unk464 = func_4737E0(receiver->unk50, D_3E3FF8);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00382E70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_003832B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00383450);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00383520);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00383700);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00383C20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00383CE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00383D40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00383DE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00383FD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00384190);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00384BA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00384C00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00384CA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00384F70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00384FD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00385070);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_003852B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_003857B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00385F70);

void func_00386060(void* object)
{
    func_003B41F0((u8*)object + 0xD0);
    ((u8*)object)[0x1DD] = 0;
    ((u8*)object)[0x2BC] = 1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_003860A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00386250);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00386730);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_003867B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00386850);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00386B50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00386D60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00386FF0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_003871B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00387300);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_003874F0);

/** Store 0x2 at receiver offset 0x1AC. */
void func_00387650(void* object)
{
    ConstantByteSetterOwnertext_003806E0* receiver = (ConstantByteSetterOwnertext_003806E0*)object;
    receiver->unk1ac = 0x2;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00387660);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_003879A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00387A60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00387B00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00388210);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00388630);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_003888A0);

void func_003889F0(void* object)
{
    func_003B24E0(object);

    if (((u8*)object)[0x39D] != 0) {
        ((u8*)object)[0xEB] = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00388A30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00388AD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00388B30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00388BD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00388DC0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00388F80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00388FE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00389420);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00389510);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00389720);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_003897E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00389930);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00389C30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00389D60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00389DD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038A910);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038A980);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038ACD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038ADC0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038AE30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038BBC0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038BFD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038C0C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038C150);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038C660);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038C7B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038C850);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038C870);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038D1B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038D570);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038D680);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038DB70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038DFF0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038E0A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038EBB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038EF70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038F0E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038F170);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038F710);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038F8C0);

void func_0038FA20(void* object)
{
    NestedWordResultOwnertext_003806E0* receiver = (NestedWordResultOwnertext_003806E0*)object;
    receiver->unk494 = func_473040(receiver->unk50, D_3E41A8);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038FA60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038FB60);
