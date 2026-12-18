#include "include_asm.h"
#include "overlays/3454-00/text_002EF9F0.h"

extern void func_003C86F0(void* object);

extern void func_003B3DF0(void* object);

extern void func_003C8A10(void);

extern void func_003C90D0(void* object);

extern void func_003C9360(void);

extern void func_002AE3F0(void* object);

extern u32 func_473390(u32 value, const void* data);

extern u32 func_473940(u32 value, const void* data);

extern const u8 D_3E1008[];
extern const u8 D_3E1018[];
extern const u8 D_3E1048[];

typedef struct N57Owner600text_002EF9F0
{
    u8 unk00[0x50];
    u32 unk50;
    u8 unk54[0x5AC];
    u32 unk600;
} N57Owner600text_002EF9F0;

typedef struct N57Owner460text_002EF9F0
{
    u8 unk00[0x50];
    u32 unk50;
    u8 unk54[0x40C];
    u32 unk460;
} N57Owner460text_002EF9F0;

typedef struct ConstantByteSetterOwnertext_002EF9F0
{
    u8 unk00[0x39D];
    u8 unk39d;
} ConstantByteSetterOwnertext_002EF9F0;

typedef struct ConditionalByteUpdate2FE0text_002EF9F0
{
    u8 unk00[0xB88];
    u32 comparison;
    u8 unkB8C[0x2454];
    u8 matchFlag;
    u8 updateFlag;
} ConditionalByteUpdate2FE0text_002EF9F0;

typedef struct ConditionalByteUpdate3010text_002EF9F0
{
    u8 unk00[0xB88];
    u32 comparison;
    u8 unkB8C[0x2484];
    u8 matchFlag;
    u8 updateFlag;
} ConditionalByteUpdate3010text_002EF9F0;

typedef struct ConditionalByteUpdate3020text_002EF9F0
{
    u8 unk00[0xB88];
    u32 comparison;
    u8 unkB8C[0x2494];
    u8 matchFlag;
    u8 updateFlag;
} ConditionalByteUpdate3020text_002EF9F0;

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002EF9F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002EFBA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002EFD20);

void func_002EFE00(void* receiver)
{
    N57Owner600text_002EF9F0* object = (N57Owner600text_002EF9F0*)receiver;
    func_002AE3F0(receiver);
    object->unk600 = func_473390(object->unk50, D_3E1008);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002EFE40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002EFF40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F00B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F0510);

void func_002F09B0(void* receiver)
{
    N57Owner600text_002EF9F0* object = (N57Owner600text_002EF9F0*)receiver;
    func_002AE3F0(receiver);
    object->unk600 = func_473940(object->unk50, D_3E1018);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F09F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F0E00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F1340);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F13A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F1420);

void func_002F18C0(void* receiver)
{
    N57Owner460text_002EF9F0* object = (N57Owner460text_002EF9F0*)receiver;
    func_002AE3F0(receiver);
    object->unk460 = func_473390(object->unk50, D_3E1048);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F1900);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F1B10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F1CE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F21C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F2600);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F26E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F27B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F28D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F2A70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F2C80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F2D10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F2E10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F2E70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F2F50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F3190);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F37B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F3850);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F3F10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F3F80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F4020);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F4080);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F4140);

void func_002F41A0(void* object)
{
}

void func_002F41B0(void* object)
{
}

void func_002F41C0(void* object)
{
}

/** Store 0x1 at receiver offset 0x39D. */
void func_002F41D0(void* object)
{
    ConstantByteSetterOwnertext_002EF9F0* receiver = (ConstantByteSetterOwnertext_002EF9F0*)object;
    receiver->unk39d = 0x1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F41E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F4280);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F4320);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F4380);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F4470);

/** Run the paired update helpers in order. */
void func_002F44B0(void* object)
{
    func_003C8A10();
    func_003C86F0(object);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F44E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F4520);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F4550);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F4640);

/** Run the paired update helpers in order. */
void func_002F4680(void* object)
{
    func_003C9360();
    func_003C90D0(object);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F46B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F46E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F4710);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F4770);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F4860);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F4890);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F48F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F4940);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F4A00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F4AC0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F4B80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F4BE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F4C80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F4D40);

void func_002F4E30(void* object)
{
}

void func_002F4E40(void* object)
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F4E50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F4EB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F4F10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5000);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F50F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5150);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5210);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F52D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5390);

void func_002F5480(void* object)
{
    func_003B3DF0((u8*)object + 0x290);
    func_003C86F0(object);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F54B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5560);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5610);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F56D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5770);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F57D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F57E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F57F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5800);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5810);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5820);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5830);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5840);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5850);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5860);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5870);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5880);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5890);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F58A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F58B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F58C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F58D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F58E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F58F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5900);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5910);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5920);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5930);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5940);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5950);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5960);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5970);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5980);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5990);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F59A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F59B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F59C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F59D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F59E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F59F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5A00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5A10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5A20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5A30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5A40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5A50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5A60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5A70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5A80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5A90);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5AA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5AB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5AC0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5AD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5AE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5AF0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5B00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5B10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5B20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5B30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5B40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5B50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5B60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5B70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5B80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5B90);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5BA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5BB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5BC0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5BD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5BE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5BF0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5C00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5C10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5C20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5C30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5C40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5C50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5C60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5C70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5C80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5C90);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5CA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5CB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5CC0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5CD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5CE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5CF0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5D00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5D10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5D20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5D30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5D40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5D50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5D60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5D70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5D80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5D90);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5DA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5DB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5DC0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5DD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5DE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5DF0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5E00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5E10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5E20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5E30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5E40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5E50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5E60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5E70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5E80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5E90);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5EA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5EB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5EC0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5ED0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5EE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5EF0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5F00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5F10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5F20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5F30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5F40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5F50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5F60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5FD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F6150);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F6620);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F66D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F6840);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F6B50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F6BB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F6D40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F6DB0);

void func_002F6F20(void* object, u32 value)
{
    ConditionalByteUpdate2FE0text_002EF9F0* receiver = (ConditionalByteUpdate2FE0text_002EF9F0*)object;
    receiver->updateFlag = 1;

    if (value == receiver->comparison)
    {
        receiver->matchFlag = 1;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F6F40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F8070);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F8870);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F89F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F8B70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F8DF0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F8FB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F9140);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F9280);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F93D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F94A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F9540);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F95C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F9920);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F9DA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FA230);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FA310);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FA500);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FAAC0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FABD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FB0C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FB500);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FB560);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FB6F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FB890);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FB920);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FB950);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FBA10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FBAD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FBFF0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FC2D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FC4C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FC720);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FC950);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FCB60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FCD90);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FCF20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FCFB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FD100);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FD180);

void func_002FD1D0(void* object, u32 value)
{
    ConditionalByteUpdate3010text_002EF9F0* receiver = (ConditionalByteUpdate3010text_002EF9F0*)object;
    receiver->updateFlag = 1;

    if (value == receiver->comparison)
    {
        receiver->matchFlag = 1;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FD1F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FD2D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FD390);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FD460);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FD5A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FDB80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FDEA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FE010);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FED60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FEF80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FF0D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FF140);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FF2C0);

void func_002FF350(void* object, u32 value)
{
    ConditionalByteUpdate3020text_002EF9F0* receiver = (ConditionalByteUpdate3020text_002EF9F0*)object;
    receiver->updateFlag = 1;

    if (value == receiver->comparison)
    {
        receiver->matchFlag = 1;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FF370);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FF480);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FF560);
