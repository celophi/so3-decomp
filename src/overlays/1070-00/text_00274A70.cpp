#include "include_asm.h"
#include "overlays/1070-00/text_00274A70.h"
#include "overlays/1070-00/text_00284BF0.h"
#include "overlays/1070-00/text_001E2B40.h"

void func_001E8430(void* object);

void func_121E80(void* owner, void* object);

extern FieldContextRef* D_001B64B0;
extern void* D_001B6620;
extern u32 D_001B65CC;

struct FieldPointerAt540Local
{
    u8 unk00[0x540];
    const u32* unk540;
};

/** Partial receiver containing the optional child pointer at offset 0x548. */
struct FieldOptionalChild548
{
    u8 unk00[0x548];
    void* unk548;
};

struct FieldIndexedTable75780
{
    u8 unk00[0x10];
    s32 count;
    u8 unk14[0x0C];
    void* table;
};

struct FieldIndexedList75760
{
    u8 unk00[0x14];
    void* table;
};

/** Partial callback interface with a method at offset 0x58. */
class FieldCallbackDispatch58Local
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

    virtual void slot4c();

    virtual void slot50();

    virtual void slot54();

    virtual void callback(u32 first, u32 second);
};

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00274A70);

void func_00237FF0(void* object);

void func_00274DB0(FieldUpdateComplete20* object)
{
    func_00237FF0(object);

    if (object->unk20_2)
    {
        return;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00274DE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00274E50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00275110);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00275180);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_002752C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00275320);

void func_00275390(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_002753A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00275460);

s32 func_002754F0(void* object)
{
    return 4;
}

s32 func_00275500(void* object)
{
    return 0;
}

void func_00275510(void* object)
{
}

float func_00275520(void* object)
{
    return 100.0f;
}

void func_00275530(void* object)
{
}

void func_00275540(void* object)
{
}

void func_00275550(void* object)
{
}

void func_00275560(void* object)
{
}

void func_00275570(void* object)
{
}

void func_00275580(void* object)
{
}

s32 func_00275590(void* object)
{
    return 0;
}

void func_002755A0(void* object)
{
}

void func_002755B0(void* object)
{
}

void func_002755C0(void* object)
{
}

s32 func_002755D0(void* object)
{
    return 0;
}

void func_002755E0(void* object)
{
}

void func_002755F0(void* object)
{
}

void func_00275600(void* object)
{
}

void func_00275610(void* object)
{
}

void func_00275620(void* object)
{
}

s32 func_00275630(void* object)
{
    return 0;
}

void func_00275640(void* object)
{
}

s32 func_00275650(void* object)
{
    return 0;
}

void func_00275660(void* object)
{
}

float func_00275670(void* object)
{
    return 0.0f;
}

void func_00275680(void* object)
{
}

void func_00275690(void* object)
{
}

s32 func_002756A0(void* object)
{
    return 0;
}

void func_002756B0(void* object)
{
}

s32 func_002756C0(void* object)
{
    return 0;
}

void func_002756D0(void* object)
{
}

float func_002756E0(void* object)
{
    return 0.0f;
}

void func_002756F0(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00275700);

void* func_00275760(const void* object, s32 index)
{
    const FieldIndexedList75760* list = (const FieldIndexedList75760*)object;
    return (u8*)list->table + (index * 7 << 4);
}

void* func_00275780(const void* object, s32 index, s32 row)
{
    const FieldIndexedTable75780* table = (const FieldIndexedTable75780*)object;
    s32 offset = index * (table->count - 1) + row;
    return (u8*)table->table + (offset << 6);
}

u32 func_002757A0(const void* object)
{
    return *(const u32*)((const u8*)object + 0x1C);
}

u32 func_002757B0(const void* object)
{
    return *(const u32*)((const u8*)object + 0x0C);
}

u32 func_002757C0(const void* object)
{
    return *(const u32*)((const u8*)object + 0x10);
}

s32 func_002757D0(void* object)
{
    return 1;
}

s32 func_002757E0(const void* object)
{
    const u32* value = (const u32*)((const u8*)object + 0x14);
    return *value != 0;
}

void func_002757F0(void* object, const void* source)
{
    u32* destinationWords = (u32*)object;
    const u32* sourceWords = (const u32*)source;
    destinationWords[3] = sourceWords[3];
    destinationWords[4] = sourceWords[4];
    ((FieldCallbackDispatch58Local*)object)->callback(destinationWords[3], destinationWords[4]);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00275830);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", __ct__17FieldGlowParticleFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00275E20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00275EA0);

float func_00275F80(void* object)
{
    return 1.0f;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00275F90);

s32 func_00276020(void* object)
{
    return 9;
}

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_00276030(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00276060);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_002765B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00276810);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00276A80);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00276AE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00276CA0);

void func_00276D80(FieldFloatOwner540* object, float value)
{
    object->unk540 = value;

    if (object->unk144 != 0)
    {
        object->unk144->unk90 = value;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00276DA0);

void func_00276FE0(FieldCappedByte4A4* object, s8 value)
{
    if (value > 4)
    {
        value = 4;
    }

    object->unk4a4 = value;
    object->unk4a5_0 = 1;
}

void func_00277020(void* receiver)
{
    FieldOptionalChild548* object = (FieldOptionalChild548*)receiver;

    if (object->unk548 != 0)
    {
        func_001E8430(object->unk548);
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00277050);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_002770A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_002772B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_002773A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00277470);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_002775C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00277610);

void* func_00277690(const FieldPointerOwner588* object)
{
    if (object->unk588 == 0)
    {
        return 0;
    }

    return object->unk588->unk48;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_002776B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00277810);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_002778B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00277980);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_002779D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00277A50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_002783E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00278420);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00278490);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00278590);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_002785D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00278620);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00278680);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_002788C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00278F00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00279040);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027A0D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027A1B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027A3A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027A500);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027AE40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027C0C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027C170);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027C3B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027C460);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027C570);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027C630);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027C780);

void func_0027D2F0(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027D300);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027D4D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027D5A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027D650);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027D710);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", __dt__23FieldAlternateModelNodeFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027DAB0);

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_0027DB50(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027DB80);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027DC10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027DCA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027DDF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027DE80);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027DFE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027E060);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027E0B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027E1F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027E330);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027E480);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027E5C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027E720);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027E880);

s32 func_0027EA30(void* receiver)
{
    FieldPointerAt540Local* object = (FieldPointerAt540Local*)receiver;
    D_001B65CC = *object->unk540;
    D_001B64B0->context->unkd4 = *object->unk540;
    return 1;
}

s32 func_0027EA60(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027EA70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027EB00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027EC40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027EDB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027EEB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027F020);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027F150);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027F710);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027F7E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027F840);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027F980);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027FAC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027FC90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027FE40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_0027FF70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_002800A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00280150);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00280260);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00280370);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_002804F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00280630);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00280810);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_002809C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00280A90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00280B10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00280CC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00280D40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00280EE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_002810B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00281130);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00281320);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00281470);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_002815B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_002817D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00281900);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", __mi__FRC10FieldVec4BRC10FieldVec4B);

void func_00281CE0(FieldWordState18* object, u32 value)
{
    object->unk18 = value;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", __ct__16FieldCommandNodeFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00281D40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00281E90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00281FC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00282110);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00282250);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00282390);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_002824C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00282680);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_002827B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00282910);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00282A40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00282B90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00282EB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00283050);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_002832B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00283450);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00283650);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00283970);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00283B00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00283C50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00283D90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00284290);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_002843F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00284530);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_002846E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00284870);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00284900);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00274A70", func_00284A00);
