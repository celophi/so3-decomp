#include "include_asm.h"
#include "overlays/3454-00/text_002CF600.h"

extern void func_002DF130(void* object, void* context);

extern void func_00278EF0(void);

extern void func_00278F30(void);

extern void func_002D6DB0(void* object);

extern void func_003B41F0(void* object);

extern void func_002AE3F0(void* object);

extern u32 func_473390(u32 value, const void* data);

extern const u8 D_3E0B60[];

typedef struct N57Owner600text_002CF600
{
    u8 unk00[0x50];
    u32 unk50;
    u8 unk54[0x5AC];
    u32 unk600;
} N57Owner600text_002CF600;

extern s32 func_003B31B0(void* object, s32 arg2, s32 arg3);

extern void func_002919A0(void* object);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002CF600);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002CF890);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002CF9D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002CFA60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002CFBD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002CFC70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002CFD50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D0080);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D00C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D0110);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D01A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D0600);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D06A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D07E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D0B70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D0C20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D0C80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D0DD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D0EB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D19E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D1AA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D1D20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D1E70);

void func_002D25E0(void* object)
{
    func_003B41F0((u8*)object + 0x290);
    ((u8*)object)[0x39D] = 0;
    ((u8*)object)[0x4FC] = 1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D2620);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D2660);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D2B30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D30A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D3390);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D3F60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D4000);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D4100);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D4790);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D4860);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D4C80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D4D70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D4FB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D5020);

s32 func_002D51E0(void* object, s32 arg2, s32 arg3)
{
    return (u8)func_003B31B0(object, arg2, arg3) != 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D5210);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D52B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D5310);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D5500);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D56F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D5790);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D5870);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D5D20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D6970);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D6A10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D6D60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D6DB0);

/** Run the paired update helpers in order. */
void func_002D6ED0(void* object)
{
    func_00278EF0();
    func_002D6DB0(object);
}

/** Run the paired update helpers in order. */
void func_002D6F00(void* object)
{
    func_00278F30();
    func_002D6DB0(object);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D6F30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D7110);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D7440);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D7540);

typedef struct FieldByte2F88
{
    u8 unk00[0x2F88];
    u8 value;
} FieldByte2F88;

void func_002D76F0(void* receiver)
{
    FieldByte2F88* object = (FieldByte2F88*)receiver;
    func_002919A0(receiver);
    object->value = 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D7720);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D7B00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D7E00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D7FF0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D8230);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D8380);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D8420);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D84D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D8520);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D85C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D85E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D8910);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D89B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D8A00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D8AD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D8E10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D8E80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D90D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D9350);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D9470);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D9510);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D9570);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D9A30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D9E70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DA5F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DA6B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DB080);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DB130);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DB1F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DB2C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DB8F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DBCD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DBFB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DC080);

void func_002DC4E0(void* receiver)
{
    N57Owner600text_002CF600* object = (N57Owner600text_002CF600*)receiver;
    func_002AE3F0(receiver);
    object->unk600 = func_473390(object->unk50, D_3E0B60);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DC520);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DC9C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DCBC0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DCCA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DD200);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DD310);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DD690);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DDC90);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DE0E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DE140);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DE150);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", __ct__18LibLookAtTransformFv);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DE1B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DE2C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DE3D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DE6F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DE8A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DEB60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DEC60);

void func_002DEE60(u8* object, void* context)
{
    if (object[0xCD1] != 0) {
        if (object[0xCDF] == 0x36) {
            func_002DF130(object, context);
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DEEA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DEF30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DEF80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DF130);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DF310);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DF5C0);
