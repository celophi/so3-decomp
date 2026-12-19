#include "include_asm.h"
#include "overlays/3454-00/text_0025DFE0.h"
#include "overlays/1067-00/delayed_link_list.h"

extern u8 D_15EF20[];

void func_00263400(void* object);

struct WrapperPointer200
{
    u8 pad00[0x200];
    void* field200;
};

void func_43B6A0(void);

void func_4D0020(void* object);

void func_4D7620(void* object);

extern u8 D_15BE00[];

struct N59Receiver78_0025DFE0
{
    u8 pad00[0x10];
    void* vtable;
    u8 pad14[0x64];
    u32 unk78;
};

void func_4D00B0(void* object);

void func_002651E0(void* object);

typedef struct ConstantByteSetterOwnertext_0025DFE0
{
    u8 unk00[0x60];
    u8 unk60;
} ConstantByteSetterOwnertext_0025DFE0;

typedef struct WordNonzeroOwnertext_0025DFE0
{
    u8 unk00[0x704];
    u32 unk704;
} WordNonzeroOwnertext_0025DFE0;

typedef struct ByteGetterOwnertext_0025DFE0
{
    u8 unk00[0x794];
    u8 unk794;
} ByteGetterOwnertext_0025DFE0;

typedef struct ByteFlagState210text_0025DFE0
{
    u8 unk00[0x210];
    u8 unk210;
    u8 unk211[0x38C];
    u8 unk59d_0_2 : 3;
    u8 unk59d_3 : 1;
    u8 unk59d_4_7 : 4;
} ByteFlagState210text_0025DFE0;

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0025DFE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0025E7A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0025E910);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0025F570);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0025F8D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0025F980);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002601B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002603B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00260420);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002607C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00260870);

s32 func_002609D0(void* object)
{
    return 3;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002609E0);

s32 func_002609F0(void* object)
{
    return 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", __dt__20FieldDelayedLinkListFv);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00260AC0);

s32 func_00260B00(void* object)
{
    return 5;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00260B10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00260BA0);

s32 func_00260BF0(void* object)
{
    return 7;
}

s32 func_00260C00(void* object)
{
    return 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", set_color_modulation__13LibColorModelFiPC10LibVector4);

void* func_00260C40(void* object)
{
    return (u8*)object + 0x570;
}

void func_00260C50(void* object, u8 value)
{
    ByteFlagState210text_0025DFE0* receiver = (ByteFlagState210text_0025DFE0*)object;
    receiver->unk210 = value;
    receiver->unk59d_3 = 1;
}

/**
 * @brief Apply the source blend mode and copy its inherited transform state.
 * @param source Blend transform to copy.
 */
void LibBlendTransform::copy_blend_state(const LibBlendTransform* source)
{
    set_blend_mode(source->blend_mode);
    LibTransform::copy_offset_transform_state(source);
}

void* func_00260CC0(void* object)
{
    return (u8*)object + 0x90;
}

void* func_00260CD0(void* object)
{
    return (u8*)object + 0x1D0;
}

void* func_00260CE0(void* object)
{
    return (u8*)object + 0x1E0;
}

void* func_00260CF0(void* object)
{
    return (u8*)object + 0x1F0;
}

s32 func_00260D00(void* object)
{
    return 0;
}

/**
 * @brief Return the image record while an image is set.
 * @return The record, or null.
 */
void* LibObject1751A0::get_data()
{
    if (image != 0)
    {
        return &record;
    }

    return 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00260D30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00260DC0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00260E00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00260E70);

s32 func_00260EC0(void* object)
{
    return 6;
}

/** Run the paired update helpers in order. */
void func_00260ED0(void* object)
{
    func_43B6A0();
    func_4D0020(object);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00260F00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00260F70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00260FB0);

void func_00261010(void* object)
{
}

void func_00261020(void* object)
{
    u8* bytes = (u8*)object;
    bytes[0x60] = bytes[0xA8];
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00261030);

void func_002610D0(void* object)
{
}

void func_002610E0(void* object)
{
}

void func_002610F0(void* object)
{
}

/**
 * @brief Return the floating-point value 0.
 * @param object Receiver or first argument; unused.
 * @return 0.0f.
 */
float func_00261100(void* object)
{
    return 0.0f;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00261110);

s32 func_002611A0(void* object)
{
    return 2;
}

s32 func_002611B0(void* object)
{
    return 4;
}

void func_002611C0(void* object)
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002611D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00261330);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002614A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002615C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00261730);

s32 func_002617C0(void* object)
{
    return 4;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002617D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00261910);

/**
 * @brief Create an object of kind 0x11; the base scene ignores the shape and data.
 * @param shape Emitter shape.
 * @param data Shape data.
 * @return The new object, or null.
 */
void* LibScene::func_0046BA00(u8 shape, void* data)
{
    return func_00471480(0x11);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002619A0);

s32 func_00261A10(void* object)
{
    return 0;
}

s32 func_00261A20(void* object)
{
    return 0;
}

s32 func_00261A30(void* object)
{
    return 0;
}

s32 func_00261A40(void* object)
{
    return 0;
}

s32 func_00261A50(void* receiver)
{
    WordNonzeroOwnertext_0025DFE0* object = (WordNonzeroOwnertext_0025DFE0*)receiver;
    return object->unk704 != 0;
}

void* func_00261A60(void* object)
{
    return (u8*)object + 0x79C;
}

/** Return the unsigned byte at receiver offset 0x794. */
u8 func_00261A70(const void* object)
{
    const ByteGetterOwnertext_0025DFE0* receiver = (const ByteGetterOwnertext_0025DFE0*)object;
    return receiver->unk794;
}

s32 func_00261A80(void* object)
{
    return 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00261A90);

void* func_00261B00(void* object, void* value)
{
    return value;
}

void* func_00261B10(void* object, void* value)
{
    return value;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00261B20);

/** Store 0x6 at receiver offset 0x60. */
void func_00261BB0(void* object)
{
    ConstantByteSetterOwnertext_0025DFE0* receiver = (ConstantByteSetterOwnertext_0025DFE0*)object;
    receiver->unk60 = 0x6;
}

/** Store 0xA at receiver offset 0x60. */
void func_00261BC0(void* object)
{
    ConstantByteSetterOwnertext_0025DFE0* receiver = (ConstantByteSetterOwnertext_0025DFE0*)object;
    receiver->unk60 = 0xA;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00261BD0);

/** Store 0x9 at receiver offset 0x60. */
void func_00261C60(void* object)
{
    ConstantByteSetterOwnertext_0025DFE0* receiver = (ConstantByteSetterOwnertext_0025DFE0*)object;
    receiver->unk60 = 0x9;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00261C70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00261CA0);

void func_00261D80(void* object)
{
    u8* bytes = (u8*)object;
    bytes[0x60] = bytes[0x125];
}

s32 func_00261D90(void* object)
{
    return 4;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00261DA0);

/** Store 0x6 at receiver offset 0x60. */
void func_00261E30(void* object)
{
    ConstantByteSetterOwnertext_0025DFE0* receiver = (ConstantByteSetterOwnertext_0025DFE0*)object;
    receiver->unk60 = 0x6;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00261E40);

s32 func_00261ED0(void* object)
{
    return 12;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00261EE0);

s32 func_00261F70(void* object)
{
    return 5;
}

void func_00261F80(void* object)
{
}

s32 func_00261F90(void* object)
{
    return 1;
}

s32 func_00261FA0(void* object)
{
    return 1;
}

s32 func_00261FB0(void* object)
{
    return 5;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00261FC0);

/** Store 0x9 at receiver offset 0x60. */
void func_00262050(void* object)
{
    ConstantByteSetterOwnertext_0025DFE0* receiver = (ConstantByteSetterOwnertext_0025DFE0*)object;
    receiver->unk60 = 0x9;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262060);

/** Store 0x6 at receiver offset 0x60. */
void func_002620F0(void* object)
{
    ConstantByteSetterOwnertext_0025DFE0* receiver = (ConstantByteSetterOwnertext_0025DFE0*)object;
    receiver->unk60 = 0x6;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262100);

/** Store 0x9 at receiver offset 0x60. */
void func_00262190(void* object)
{
    ConstantByteSetterOwnertext_0025DFE0* receiver = (ConstantByteSetterOwnertext_0025DFE0*)object;
    receiver->unk60 = 0x9;
}

/** Store 0x7 at receiver offset 0x60. */
void func_002621A0(void* object)
{
    ConstantByteSetterOwnertext_0025DFE0* receiver = (ConstantByteSetterOwnertext_0025DFE0*)object;
    receiver->unk60 = 0x7;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002621B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262460);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262480);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002625A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002625B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002625C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002625D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002625E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002625F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262600);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262610);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262620);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262630);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262640);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262650);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262660);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262670);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262680);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262690);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002626A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002626B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002626C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002626D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002626E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002626F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262700);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262710);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262720);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262730);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262740);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262750);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262760);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262770);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262780);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262790);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002627A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002627B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002627C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002627D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002627E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002627F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262800);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002628E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262920);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262980);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262A60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262B00);

void func_002631C0(void* object)
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002631D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002632B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00263400);

void* func_002634F0(void* object)
{
    ((WrapperPointer200*)object)->field200 = D_15EF20;
    func_00263400(object);
    return object;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00263530);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", __dt__18FieldShapeResourceFv);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002639A0);

void func_00263EA0(void* object)
{
}

void func_00263EB0(void* object)
{
}

void func_00263EC0(void* object)
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00263ED0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00264560);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002645D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00264740);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002647A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002647C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00264A40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00264A70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00264D20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00264D50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00264E00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00264E50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00264F40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00265030);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00265080);

void* func_002650C0(void* receiver)
{
    N59Receiver78_0025DFE0* object = (N59Receiver78_0025DFE0*)receiver;
    func_4D7620(receiver);
    object->vtable = D_15BE00;
    object->unk78 = 0;
    return receiver;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00265100);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002651E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00265540);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00265590);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00265660);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002656C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00265780);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002658E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00265A50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00265BD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00265F20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00266080);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00266270);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002662B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00266400);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00266650);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002667D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00266AE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00266C90);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00266CC0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00267810);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00267990);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00267DE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00267EE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00267FE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002680B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002681E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002683E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00268550);

s32 func_00268640(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00268650);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002686C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00268770);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00268940);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002689C0);

void func_00268A70(void* object)
{
    func_002651E0(object);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00268A90);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00268B10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00268B60);

void func_00268FB0(void* receiver)
{
    u8* object = (u8*)receiver;
    *(u8*)(object + 0x64) = 1;
    *(volatile u32*)0x10009020 = 0;
    *(volatile u32*)0x10009030 = *(u32*)(object + 0x110);
    *(volatile u32*)0x1000E010 = 2;
    *(volatile u32*)0x10009000 = 0x105;
}

void func_00268FF0(void* object)
{
    func_4D00B0(object);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00269010);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00269040);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00269A30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00269CD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00269F70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026A490);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026A5E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026A760);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026A770);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026A810);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026A8C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026A940);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026AE10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026AEA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026B080);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026B270);

void func_0026B5A0(void* object)
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026B5B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026B600);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026B710);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026BD50);

void func_0026C720(void* object)
{
}

void func_0026C730(void* object)
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026C740);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026C840);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026C890);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026C8D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026CB40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026CCA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026CCE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026CDF0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026D2F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026D3E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026D6A0);

void func_0026D6F0(void* object)
{
    func_4D00B0(object);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026D710);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026D740);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026DD20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026DE60);

