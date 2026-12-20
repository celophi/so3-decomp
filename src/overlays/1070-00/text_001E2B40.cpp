#include "include_asm.h"
#include "overlays/1070-00/text_001E2B40.h"

void func_494D80(void* object);

extern u8 D_179B40[];

void func_001E5080(void* object, s32 value);

void func_001F1380(void* object, s32 value);

s32 func_001FD640(void);

void func_46E730(void* object, void* value, s32 enabled);

void func_002F4250(void* object);

void func_002F4580(void* object);

void func_4E8EE0(void* object, ...);

void func_001FCCA0(void* object);

s32 func_001FCF10(void);

void func_001FD9E0(void* object);

void func_001FE050(void);

void func_001FDE00(void* object);

void* operator new(u32 size, s32 line, const char* file);

void* func_001E4EB0(void* object);

void func_115C20(s32 error, const char* file, s32 code, s32 arg3, s32 arg4, s32 arg5,
                             s32 arg6);

extern u8 D_51E050[];
extern char D_334380[];
extern char D_16AAD0[];
extern float D_001B66B4;
extern void* g_renderer;

void func_120ED0(void* object);

extern void* D_001B6620;

void func_121E80(void* owner, void* object);

void func_43AC90(void* object);

void func_001EEA50(void* object);

void func_46E760(void* object, s32 value);

void func_46E860(void* object, s32 value);

void func_001E4A50(void* object);

/** Partial callback interface with a virtual method at offset 0x5C. */
class FieldCallbackDispatch5C
{
public:
    virtual void slot08();

    virtual void slot0c();

    virtual void slot10();

    virtual void slot14();

    virtual void slot18();

    virtual void slot1c();

    virtual void slot20();

    virtual void slot24();

    virtual void slot28();

    virtual void slot2c();

    virtual void slot30();

    virtual void slot34();

    virtual void slot38();

    virtual void slot3c();

    virtual void slot40();

    virtual void slot44();

    virtual void slot48();

    virtual s32 slot4c();

    virtual void slot50();

    virtual void slot54();

    virtual void slot58();

    virtual void callback();
};

/** Secondary callback interface with a vtable following three leading words. */
class FieldSecondaryCallback08
{
public:
    u32 unk00;
    u32 unk04;
    u32 unk08;

    virtual void slot08(s32 value);

    virtual void slot0c();

    virtual void slot10();

    virtual void slot14(void* value);

    virtual void slot18();

    virtual void slot1c(void* value);

    u32 unk10;
    void* unk14;
};

/** Minimal observed prefix containing the byte fields accessed here. */
struct FieldByteClear60
{
    u8 unk00[0x60];
    u8 unk60;
};

/** Minimal observed prefix containing the byte fields accessed here. */
struct FieldByteCopyA8
{
    u8 unk00[0x60];
    u8 unk60;
    u8 unk61[0x47];
    u8 unka8;
};

/** Partial receiver with a child pointer and update flag at offsets 0xA8/0xB0. */
struct FieldConditionalProcessorA8
{
    u8 unk00[0xA8];
    void* unka8;
    u8 unkac[4];
    u32 unkb0;
};

/** Partial receiver with a child callback at 0xA8 and a value at 0x80. */
struct FieldProcessingReceiver2C60
{
    u8 unk00[0x80];
    void* unk80;
    u8 unk84[0x24];
    FieldSecondaryCallback08* unka8;
};

/** Partial input containing the optional child callback at 0xA8. */
struct FieldProcessingSourceA8
{
    u8 unk00[0xA8];
    void* unka8;
};

/** Partial receiver holding its allocated child pointer at offset 0xA8. */
struct FieldOwnedChildA8
{
    u8 unk00[0xA8];
    void* unka8;
};

/** Partial initialization state with its vtable, flag, and float fields. */
struct FieldInitializationState3030
{
    void* vtable;
    u8 unk04[0x74];
    u32 unk78;
    u8 unk7c[0x24];
    float unkA0;
    float unkA4;
    void* unka8;
    u32 unkac;
    u32 unkb0;
};

/** Receiver fields read while processing its optional child. */
struct FieldProcessingReceiver2E80
{
    u8 unk00[0x4C];
    u8 unk4c;
    u8 unk4d[0x2F];
    s32 unk7c;
    void* unk80;
    u8 unk84[0x1C];
    float unkA0;
    float unkA4;
    FieldSecondaryCallback08* unka8;
    u8 unkac[4];
    s32 unkb0;
};

/** Child values copied or updated during receiver processing. */
struct FieldProcessingChild2E80
{
    u8 unk00[0x14];
    void* unk14;
    u8 unk18[0x3C];
    float unk54;
    u8 unk58[0x14];
    float unk6C;
};

/** Observed signed input halfwords and the stored result bits. */
struct FieldHalfwordUpdate114
{
    u8 unk00[0xF0];
    u8 unkf0;
    u8 unkf1[0x1F];
    s16 unk110;
    s16 unk112;
    u16 unk114;
};

/** Minimal observed prefix containing the eight cleared word slots. */
struct FieldWordReset30
{
    u8 unk00[0x14];
    u32 unk14;
    u32 unk18;
    u32 unk1c;
    u32 unk20;
    u32 unk24;
    u32 unk28;
    u32 unk2c;
    u32 unk30;
};

/** Minimal observed prefix containing the accessed word bits. */
struct FieldWordAccess20
{
    u8 unk00[0x20];
    u32 unk20;
};

/** Minimal observed prefix containing the accessed word bits. */
struct FieldWordAccess24
{
    u8 unk00[0x24];
    u32 unk24;
};

/** Minimal observed prefix containing the accessed byte. */
struct FieldByteStore28
{
    u8 unk00[0x28];
    u8 unk28;
};

/** Minimal observed prefix containing the accessed byte. */
struct FieldSignedByteRead28
{
    u8 unk00[0x28];
    s8 unk28;
};

/** Minimal observed prefix containing the unsigned byte. */
struct FieldUnsignedByteAccess0C
{
    u8 unk00[0x0C];
    u8 unk0C;
};

/** Minimal observed prefix containing the unsigned byte. */
struct FieldUnsignedByteAccess08
{
    u8 unk00[0x08];
    u8 unk08;
};

/** Minimal observed prefix containing the unsigned halfword. */
struct FieldUnsignedHalfwordAccess0A
{
    u8 unk00[0x0A];
    u16 unk0A;
};

/** Minimal observed prefix containing the accessed word. */
struct FieldWordAccess98
{
    u8 unk00[0x98];
    u32 unk98;
};

/** Minimal observed prefix containing the accessed word. */
struct FieldWordAccess9C
{
    u8 unk00[0x9C];
    u32 unk9C;
};

/** Minimal observed prefix containing the accessed word. */
struct FieldWordAccess04
{
    u8 unk00[0x04];
    u32 unk04;
};

/** Minimal observed prefix containing the accessed word. */
struct FieldWordRead10
{
    u8 unk00[0x10];
    u32 unk10;
};

/** Minimal observed prefix containing the unsigned byte. */
struct FieldUnsignedByteAccess0D
{
    u8 unk00[0x0D];
    u8 unk0D;
};

/** Minimal observed prefix containing the unsigned byte. */
struct FieldByteStore12C
{
    u8 unk00[0x12C];
    u8 unk12C;
};

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E2B40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", __dt__17FieldShapedObjectFv);

s32 func_001E2C20(void* object)
{
    return 4;
}

void func_001E2C30(void* object)
{
}

/**
 * @brief Copy an aligned 16-byte value to offset 0x20.
 * @param object Receiver containing the aligned destination value.
 * @param source Aligned value to copy.
 */
void func_001E2C40(FieldCopy2C40* object, const unsigned __int128* source)
{
    object->unk20 = *source;
}

void func_001E2C50(void* object)
{
}

s32 func_001E2C60(void* receiver, void* source)
{
    FieldProcessingReceiver2C60* object = (FieldProcessingReceiver2C60*)receiver;
    FieldProcessingSourceA8* input = (FieldProcessingSourceA8*)source;

    if (func_001FCF10() == 0)
    {
        return 0;
    }

    void* child = input->unka8;

    if (child != 0)
    {
        if (((FieldCallbackDispatch5C*)object)->slot4c() == 0)
        {
            return 0;
        }

        object->unka8->unk14 = object->unk80;
        object->unka8->slot14(child);
        object->unka8->slot1c(object->unk80);
    }

    return 1;
}

void func_001E2D20(void* object)
{
}

void func_001E2D30(void* object)
{
}

void func_001E2D40(void* receiver)
{
    FieldConditionalProcessorA8* object = (FieldConditionalProcessorA8*)receiver;
    func_001FCCA0(object);

    if (object->unkb0 != 0 && object->unka8 == 0)
    {
        ((FieldCallbackDispatch5C*)object)->slot48();
    }
}

void func_001E2D90(void* receiver)
{
    FieldConditionalProcessorA8* object = (FieldConditionalProcessorA8*)receiver;
    func_001FDE00(object);

    if (object->unka8 != 0)
    {
        ((FieldSecondaryCallback08*)object->unka8)->slot10();
    }
}

void func_001E2DD0(void* object)
{
}

s32 func_001E2DE0(void)
{
    return func_001FD640() != 0;
}

void func_001E2E00(void* receiver, void* value, s32 enabled)
{
    FieldConditionalProcessorA8* object = (FieldConditionalProcessorA8*)receiver;

    if (object->unkb0 != 0)
    {
        func_46E730(object->unka8, value, enabled != 0);
    }
}

void func_001E2E30(void* receiver)
{
    FieldConditionalProcessorA8* object = (FieldConditionalProcessorA8*)receiver;
    func_001FD9E0(object);
    object->unkb0 = 0;

    if (object->unka8 != 0)
    {
        ((FieldSecondaryCallback08*)object->unka8)->slot08(1);
    }

    object->unka8 = 0;
}

void func_001E2E80(void* receiver)
{
    FieldProcessingReceiver2E80* object = (FieldProcessingReceiver2E80*)receiver;

    if (((FieldCallbackDispatch5C*)object)->slot4c() != 0)
    {
        FieldProcessingChild2E80* child = (FieldProcessingChild2E80*)object->unka8;
        ((FieldSecondaryCallback08*)child)->slot1c(object->unk80);
        func_46E860(child, object->unkb0);
        func_46E760(child, object->unk7c);
        func_001E4A50(child);
        child->unk14 = object->unk80;
        object->unkA4 = 2.0f * child->unk54;
        object->unkA0 = child->unk6C;
    }
}

void func_001E2F20(FieldWordStateD4* object, u32 value)
{
    object->unkd4 = value;
}

s32 func_001E2F30(void* receiver)
{
    FieldOwnedChildA8* object = (FieldOwnedChildA8*)receiver;
    void* child = operator new(0x150, 0x2B, D_334380);

    if (child != 0)
    {
        child = func_001E4EB0(child);
    }

    object->unka8 = child;

    if (object->unka8 == 0)
    {
        func_115C20(0x2E, D_334380, 0xA081, 0, 0, 0, 0);
        return 0;
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E2FC0);

void* func_001E3030(void* receiver)
{
    FieldInitializationState3030* object = (FieldInitializationState3030*)receiver;
    func_001FE050();
    object->vtable = D_16AAD0;
    object->unkac = 0;
    object->unkb0 = 0;
    object->unka8 = 0;
    object->unkA0 = 50.0f;
    object->unkA4 = 180.0f;
    object->unk78 |= 1;
    return object;
}

s32 func_001E3090(void* object)
{
    return 3;
}

void func_001E30A0(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

void func_001E30D0(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E30E0);

u8 func_001E3660(const FieldByteState14* object)
{
    return object->unk14;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E3670);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E3A70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E3AB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", __dt__15FieldMenuCameraFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E41C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", __dt__16FieldClass16AB90Fv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", __dt__16FieldClass16AB80Fv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", __dt__16FieldClass16AB70Fv);

void func_001E4440(void* object)
{
}

s32 func_001E4450(void* object)
{
    return 3;
}

void func_001E4460(void* object)
{
    if (object != 0)
    {
        ((FieldUnaryCallback*)object)->callback(1);
    }
}

void func_001E4490(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E44A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E44B0);

void* func_001E4540(void* object)
{
    return (u8*)object + 0x90;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E4550);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E45F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E46F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E4790);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E4820);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E48B0);

void func_001E4A00(unsigned __int128* first, unsigned __int128* second, const unsigned __int128* source)
{
    unsigned __int128 value = *source;
    *second = value;
    *first = value;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", __as__14FieldBoxBoundsFRC14FieldBoxBounds);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E4A50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E4D90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E4EB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", __dt__18FieldShapeResourceFv);

/**
 * @brief Copy an aligned 16-byte value to offset 0x20.
 * @param object Receiver containing the aligned destination value.
 * @param source Aligned value to copy.
 */
void func_001E5000(FieldCopy5000* object, const unsigned __int128* source)
{
    object->unk20 = *source;
}

/**
 * @brief Copy an aligned 16-byte value to offset 0x20.
 * @param object Receiver containing the aligned destination value.
 * @param source Aligned value to copy.
 */
void func_001E5010(FieldCopy5010* object, const unsigned __int128* source)
{
    object->unk20 = *source;
}

/**
 * @brief Store three floating-point values and set the following value to one.
 * @param object Receiver whose values are initialized.
 * @param first Value to store at offset 0x20.
 * @param second Value to store at offset 0x24.
 * @param third Value to store at offset 0x28.
 */
void func_001E5020(FieldFloatValues20* object, float first, float second, float third)
{
    object->unk20 = first;
    object->unk24 = second;
    object->unk28 = third;
    object->unk2c = 1.0f;
}

void func_001E5040(void* object)
{
}

void func_001E5050(void* object)
{
    func_001E5080(object, 1);
}

s32 func_001E5070(void* object)
{
    return 8;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E5080);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E5250);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E52C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", __dt__17FieldReleaseRingsFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", __ct__17FieldReleaseRingsFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E5440);

/**
 * @brief Set the update byte to one and copy an aligned 16-byte value.
 * @param object Receiver containing the update byte and destination value.
 * @param source Aligned value to copy.
 */
void func_001E5750(FieldCopy5750* object, const unsigned __int128* source)
{
    object->unk50 = 1;
    object->unk20 = *source;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E5770);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E5AF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E5B40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E5BB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", __ct__16FieldCameraShakeFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E5D10);

void func_001E5DA0(void* object)
{
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E5DC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E5E60);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E5EE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E60B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E6280);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E6410);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E6C20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E6C80);

s32 func_001E6D10(void* object)
{
    return 1;
}

s32 func_001E6D20(void* object)
{
    return 1;
}

float func_001E6D30(void* object)
{
    return D_001B66B4;
}

void func_001E6D40(void* object)
{
    func_121E80(D_001B6620, object);
}

void func_001E6D60(FieldWordState70* object, u32 value)
{
    object->unk70 = value;
}

void func_001E6D70(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", __dt__24FieldKeyedAnimationEntryFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E6E30);

void func_001E7020(FieldKeyedFlagElement28* object, s32 value)
{
    object->unk1c = 0.0f;
    object->unk20 = 0;
    object->unk24 = (float)value;
    object->unk2c_0 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", __ct__24FieldKeyedAnimationEntryFPvUi);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E7110);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E7190);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", __dt__21FieldMapAnimationListFv);

s32 func_001E73D0(void* object)
{
    return 4;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E73E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E73F0);

s32 func_001E7480(void* object)
{
    return 0;
}

void func_001E7490(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E74C0);

void func_001E7600(void* object, s32 value)
{
    FieldWordReset30* state = (FieldWordReset30*)object;

    state->unk14 = 0;
    state->unk18 = 0;
    state->unk1c = 0;
    state->unk20 = 0;
    state->unk24 = 0;
    state->unk28 = 0;
    state->unk2c = 0;
    state->unk30 = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E7630);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E7770);

s32 func_001E77E0(void* object)
{
    return 0;
}

s32 func_001E77F0(void* object)
{
    return 11;
}

s32 func_001E7800(void* object)
{
    return 1;
}

s32 func_001E7810(void* object)
{
    return 0;
}

s32 func_001E7820(void* object)
{
    return 0;
}

s32 func_001E7830(const FieldWordState704* object)
{
    return object->unk704 != 0;
}

void* func_001E7840(void* object)
{
    return (u8*)object + 0x79C;
}

u8 func_001E7850(const FieldByteState794* object)
{
    return object->unk794;
}

s32 func_001E7860(void* object)
{
    return 0;
}

void func_001E7870(FieldByteFlagState210* object, u32 value)
{
    object->unk210 = value;
    object->unk59d_3 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E7890);

void* func_001E78E0(void* object)
{
    return (u8*)object + 0x90;
}

void* func_001E78F0(void* object)
{
    return (u8*)object + 0x1D0;
}

void* func_001E7900(void* object)
{
    return (u8*)object + 0x1E0;
}

void* func_001E7910(void* object)
{
    return (u8*)object + 0x1F0;
}

void func_001E7920(FieldCopy7920* object, const unsigned __int128* source)
{
    object->unk50 = 1;
    object->unk20 = *source;
}

void func_001E7940(FieldFloatUpdate7940* object, float first, float second, float third)
{
    object->unk50 = 1;
    object->unk20 = first;
    object->unk24 = second;
    object->unk28 = third;
    object->unk2c = 1.0f;
}

void func_001E7960(FieldFloatUpdate7960* object, float first, float second, float third, float fourth)
{
    object->unk50 = 1;
    object->unk30 = first;
    object->unk34 = second;
    object->unk38 = third;
    object->unk3c = fourth;
}

void func_001E7980(FieldCopy7980* object, const unsigned __int128* source)
{
    object->unk50 = 1;
    object->unk30 = *source;
}

void func_001E79A0(FieldCopy79A0* object, const unsigned __int128* source)
{
    object->unk50 = 1;
    object->unk30 = *source;
}

void func_001E79C0(FieldCopy79A0* object)
{
    object->unk50 = 1;
    func_4E8EE0(&object->unk30);
}

void func_001E79F0(FieldCopy79A0* object)
{
    object->unk50 = 1;
    func_4E8EE0(&object->unk30);
}

/** Receiver fields initialized by func_001E7A20. */
struct FieldVectorInit7A20
{
    u8 unk00[0x30];
    u8 value[0x10];
    u8 unk40[0x10];
    u8 state;
};

struct FieldVectorValue7A20
{
    float x;
    float y;
    float z;
    float w;
};

/**
 * @brief Set the vector state and initialize its value.
 * @param object Receiver containing the vector and state fields.
 * @param x First vector component.
 * @param y Second vector component.
 * @param z Third vector component.
 */
void func_001E7A20(FieldVectorInit7A20* object, float x, float y,
                               float z)
{
    object->state = 1;
    FieldVectorValue7A20 value;
    value.x = x;
    value.w = 1.0f;
    value.y = y;
    value.z = z;
    func_4E8EE0(&object->value, &value);
}

void func_001E7A60(FieldCopy7A60* object, const unsigned __int128* source)
{
    object->unk50 = 1;
    object->unk40 = *source;
}

void func_001E7A80(FieldCopy7A80* object, const unsigned __int128* source)
{
    object->unk50 = 1;
    object->unk40 = *source;
}

void func_001E7AA0(FieldFloatUpdate7AA0* object, float first, float second, float third)
{
    object->unk50 = 1;
    object->unk40 = first;
    object->unk44 = second;
    object->unk48 = third;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E7AC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", build_packet__26FieldReflectionShadowModelFPCvPv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E82C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E83A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E8430);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E84B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", update__16FieldClass1511F0Fv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E8A70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E8C40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E8E80);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E95E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", build_packet__20FieldReflectionModelFPCvPv);

s32 func_001E96B0(void* object)
{
    return 0;
}

s32 func_001E96C0(void* object)
{
    return 0;
}

void* func_001E96D0(void* object, void* value)
{
    return value;
}

void* func_001E96E0(void* object, void* value)
{
    return value;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", destroy__12LibModelBaseFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E9740);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E97A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E9850);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E9860);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E9870);

void func_001E9AE0(void* object)
{
}

s32 func_001E9AF0(void* object)
{
    return 2;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E9B00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E9B70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E9C70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E9DE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001E9F30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EA040);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EA100);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EA1F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EA280);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EA2F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EA7B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EA970);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EAA80);

void func_001EAD20(void* object)
{
    func_002F4250(object);
    func_002F4580(object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EAD50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EAE30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EB2D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", __dt__17FieldFollowMotionFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EB4A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EB530);

s32 func_001EB5A0(void* object)
{
    return 16;
}

void func_001EB5B0(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

void func_001EB5E0(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EB5F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EB690);

u16 func_001EB720(const FieldHalfwordState94* object)
{
    return object->unk94;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EB730);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EB8B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EB9A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EBA50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EBB00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", __dt__16LibMovementStateFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EBBF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EBC50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EBCC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EBD40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EBDC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EBE20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EBE90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EBFA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EC010);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EC1B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EC280);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EC300);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EC380);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EC3F0);

void func_001EC4D0(void* object)
{
    func_43AC90(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EC500);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EC700);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EC820);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", update__17FieldCursorParkerFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EC980);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001ECAA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", __ct__17FieldCursorParkerFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001ECB90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001ECD70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001ECE10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001ECEA0);

void func_001ED200(void* object)
{
    FieldHalfwordUpdate114* state = (FieldHalfwordUpdate114*)object;

    state->unk114 = state->unk110 * state->unkf0 + state->unk112;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001ED220);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001ED4D0);

void func_001ED580(FieldDimensionState* object, float first, float second)
{
    object->unkfc = first;
    object->unk100 = second;
}

void func_001ED590(FieldDimensionState* object, float first, float second)
{
    object->unkf4 = first;
    object->unkf8 = second;
}

void func_001ED5A0(FieldDimensionState* object, s32 first, s32 second)
{
    object->unkf0 = first;
    object->unkf1 = second;
    object->unk10c = object->unkf0 * object->unkf1 - 1;
}

void func_001ED5C0(FieldByteStateAD* object, u8 value)
{
    object->unkad = value;
}

s32 func_001ED5D0(FieldDimensionUpdateState* object, float first, float second)
{
    object->unkf4 = first;
    object->unkf8 = second;
    object->unkc0 = object->unkf4;
    object->unkc4 = second;
    object->unke5 = 1;
    object->unkae = 1;
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001ED600);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001ED680);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001ED750);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001ED7F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001ED8E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001ED9A0);

void func_001EDA00(void* object)
{
    FieldByteClear60* state = (FieldByteClear60*)object;

    state->unk60 = 0;
}

void func_001EDA10(void* object)
{
}

s32 func_001EDA20(void* object)
{
    return 0;
}

bool func_001EDA30(float value)
{
    return value < 0.0f;
}

void* func_001EDA50(void)
{
    return D_51E050;
}

void func_001EDA60(void* object)
{
}

s32 func_001EDA70(void* object)
{
    return 0;
}

void func_001EDA80(void* object)
{
}

void func_001EDA90(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EDAA0);

void func_001EDB10(void* object)
{
}

void func_001EDB20(void* object)
{
    FieldByteCopyA8* state = (FieldByteCopyA8*)object;

    state->unk60 = state->unka8;
}

s32 func_001EDB30(void* object)
{
    return 4;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EDB40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EDB90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EDBA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EDBB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EDBC0);

s32 func_001EDBD0(const FieldTimeState* object)
{
    s32 value = 0;
    value += object->hours * 3600;
    value += object->minutes * 60;
    value += object->seconds;
    return value;
}

void func_001EDC10(FieldTimeState* object, u32 value)
{
    object->unk00 = value;
}

void func_001EDC20(FieldTimeState* object, u32 seconds)
{
    if (seconds == 0)
    {
        object->unk00 = object->hours = object->minutes = object->seconds = 0;
    }
    else
    {
        object->seconds = seconds % 60;
        object->minutes = (seconds / 60) % 60;

        if (seconds >= 3600000)
        {
            object->hours = 999;
            object->minutes = 59;
            object->seconds = 59;
        }
        else
        {
            object->hours = seconds / 3600;
        }
    }
}

void func_001EDCE0(void)
{
    func_120ED0(g_renderer);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", second_digit__13FieldDurationFi);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", minute_digit__13FieldDurationFi);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", hour_digit__13FieldDurationFi);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", reset_seconds__13FieldDurationFUi);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EE010);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EE110);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", __ct__13FieldDurationFv);

void func_001EE190(void* object, u32 value)
{
    FieldWordAccess20* state = (FieldWordAccess20*)object;

    state->unk20 = value;
}

u32 func_001EE1A0(const void* object)
{
    const FieldWordAccess20* state = (const FieldWordAccess20*)object;

    return state->unk20;
}

void func_001EE1B0(void* object, u32 value)
{
    FieldWordAccess24* state = (FieldWordAccess24*)object;

    state->unk24 = value;
}

u32 func_001EE1C0(const void* object)
{
    const FieldWordAccess24* state = (const FieldWordAccess24*)object;

    return state->unk24;
}

void func_001EE1D0(void* object, u32 value)
{
    FieldByteStore28* state = (FieldByteStore28*)object;

    state->unk28 = value;
}

s32 func_001EE1E0(const void* object)
{
    const FieldSignedByteRead28* state = (const FieldSignedByteRead28*)object;

    return state->unk28;
}

s32 func_001EE1F0(void* object)
{
    return 0;
}

s32 func_001EE200(void* object)
{
    return 0;
}

s32 func_001EE210(void* object)
{
    return 0;
}

s32 func_001EE220(void* object)
{
    return 0;
}

s32 func_001EE230(void* object)
{
    return 0;
}

s32 func_001EE240(void* object)
{
    return 0;
}

void func_001EE250(void* object)
{
}

s32 func_001EE260(void* object)
{
    return 0;
}

void func_001EE270(void* object)
{
}

void func_001EE280(void* object)
{
}

void func_001EE290(void* object)
{
}

s32 func_001EE2A0(void* object)
{
    return 0;
}

s32 func_001EE2B0(void* object)
{
    return 0;
}

s32 func_001EE2C0(void* object)
{
    return 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EE2D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EE370);

void func_001EE3D0(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EE3E0);

void func_001EE490(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EE4A0);

/**
 * @brief Initialize the receiver's child at 0x14 when enabled.
 * @param object Receiver containing the child storage.
 * @param enabled Whether the child should be initialized.
 * @return One when initialized, otherwise zero.
 */
s32 func_001EE530(void* object, s32 enabled)
{
    if (enabled == 0)
    {
        return 0;
    }

    func_001EEA50((u8*)object + 0x14);
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EE570);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EE5E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EE670);

/**
 * @brief Invoke the receiver's callback at vtable offset 0x5C.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_001EE7D0(void* object)
{
    ((FieldCallbackDispatch5C*)object)->callback();
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", __dt__19FieldMenuControllerFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", __ct__19FieldMenuControllerFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EE930);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EE9D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EEA50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EEB10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EEBA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EEC20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EEC70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", __dt__15LibListReceiverFv);

void func_001EED50(void* object, u32 value)
{
    FieldUnsignedByteAccess0C* state = (FieldUnsignedByteAccess0C*)object;

    state->unk0C = value;
}

u32 func_001EED60(const void* object)
{
    const FieldUnsignedByteAccess0C* state = (const FieldUnsignedByteAccess0C*)object;

    return state->unk0C;
}

void func_001EED70(void* object, u32 value)
{
    FieldUnsignedByteAccess08* state = (FieldUnsignedByteAccess08*)object;

    state->unk08 = value;
}

u32 func_001EED80(const void* object)
{
    const FieldUnsignedByteAccess08* state = (const FieldUnsignedByteAccess08*)object;

    return state->unk08;
}

void func_001EED90(void* object, u32 value)
{
    FieldUnsignedHalfwordAccess0A* state = (FieldUnsignedHalfwordAccess0A*)object;

    state->unk0A = value;
}

u32 func_001EEDA0(const void* object)
{
    const FieldUnsignedHalfwordAccess0A* state = (const FieldUnsignedHalfwordAccess0A*)object;

    return state->unk0A;
}

void func_001EEDB0(void* object, u32 value)
{
    FieldWordAccess98* state = (FieldWordAccess98*)object;

    state->unk98 = value;
}

u32 func_001EEDC0(const void* object)
{
    const FieldWordAccess98* state = (const FieldWordAccess98*)object;

    return state->unk98;
}

void func_001EEDD0(void* object, u32 value)
{
    FieldWordAccess9C* state = (FieldWordAccess9C*)object;

    state->unk9C = value;
}

u32 func_001EEDE0(const void* object)
{
    const FieldWordAccess9C* state = (const FieldWordAccess9C*)object;

    return state->unk9C;
}

void func_001EEDF0(void* object, u32 value)
{
    FieldWordAccess04* state = (FieldWordAccess04*)object;

    state->unk04 = value;
}

u32 func_001EEE00(const void* object)
{
    const FieldWordAccess04* state = (const FieldWordAccess04*)object;

    return state->unk04;
}

u32 func_001EEE10(const void* object)
{
    const FieldWordRead10* state = (const FieldWordRead10*)object;

    return state->unk10;
}

void func_001EEE20(void* object)
{
}

void func_001EEE30(void* object)
{
}

void func_001EEE40(void* object)
{
}

void func_001EEE50(void* object)
{
}

void func_001EEE60(void* object)
{
}

void func_001EEE70(void* object)
{
}

void func_001EEE80(void* object)
{
}

void func_001EEE90(void* object)
{
}

void func_001EEEA0(void* object)
{
}

void func_001EEEB0(void* object)
{
}

void func_001EEEC0(void* object)
{
}

void func_001EEED0(void* object)
{
}

void func_001EEEE0(void* object)
{
}

void func_001EEEF0(void* object)
{
}

void func_001EEF00(void* object)
{
}

void func_001EEF10(void* object)
{
}

void func_001EEF20(void* object)
{
}

void func_001EEF30(void* object)
{
}

void func_001EEF40(void* object)
{
}

void func_001EEF50(void* object)
{
}

s32 func_001EEF60(void* object)
{
    return 0;
}

s32 func_001EEF70(void* object)
{
    return 0;
}

s32 func_001EEF80(void* object)
{
    return 0;
}

s32 func_001EEF90(void* object)
{
    return 0;
}

s32 func_001EEFA0(void* object)
{
    return 0;
}

s32 func_001EEFB0(void* object)
{
    return 0;
}

s32 func_001EEFC0(void* object)
{
    return 0;
}

s32 func_001EEFD0(void* object)
{
    return 0;
}

s32 func_001EEFE0(void* object)
{
    return 0;
}

s32 func_001EEFF0(void* object)
{
    return 0;
}

void func_001EF000(void* object)
{
}

void func_001EF010(void* object)
{
}

u32 func_001EF020(const void* object)
{
    const FieldUnsignedByteAccess0D* state = (const FieldUnsignedByteAccess0D*)object;

    return state->unk0D;
}

void func_001EF030(void* object, u32 value)
{
    FieldUnsignedByteAccess0D* state = (FieldUnsignedByteAccess0D*)object;

    state->unk0D = value;
}

void func_001EF040(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EF050);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EF0E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EF170);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EF330);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EF390);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EF3C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EF410);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EF4F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EF580);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EF5F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EF660);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EF6C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EF770);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EF8E0);

void* func_001EF980(void* object)
{
    func_494D80(object);
    *(void**)object = D_179B40;
    *(u32*)((u8*)object + 0x44) = 0;
    *((u8*)object + 0x3C) = 4;
    return object;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EF9C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EFA40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EFAB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EFB10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EFD30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EFD70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001EFFA0);

void func_001F00D0(void* object, u32 value)
{
    FieldByteStore12C* state = (FieldByteStore12C*)object;

    state->unk12C = value;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F00E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F0470);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F04D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F0540);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F0610);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F07E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F0930);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F0AF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F0B90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F0CC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F1220);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", __ct__25FieldDictionaryListWindowFP13FieldMainMenu);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F1380);

void func_001F1500(void* object)
{
    func_001F1380(object, 1);
}

void func_001F1520(void* object)
{
    func_001F1380(object, 0);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F1540);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F15C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F16F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F19D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F1E10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F1E80);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F1EE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F1FC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F20A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F2180);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F22F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F2440);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F25B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F28F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F2950);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F29D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001E2B40", func_001F2AC0);
