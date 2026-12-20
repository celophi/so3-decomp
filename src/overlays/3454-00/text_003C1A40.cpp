#include "include_asm.h"
#include "overlays/3454-00/text_003C1A40.h"

extern void func_003B06B0(void* object);

typedef struct FloatScaleStateView
{
    u8 pad00[0x28];
    float unk28;
    float unk2C;
    u8 pad30[0x30];
    float unk60;
    u8 pad64[0x0C];
    float unk70;
} FloatScaleStateView;

typedef struct ConstantByteSetterOwnertext_003C1A40
{
    u8 unk00[0x528];
    u8 unk528;
} ConstantByteSetterOwnertext_003C1A40;

typedef struct SourceByteStateSetterOwnertext_003C1A40
{
    u8 unk00[0x48];
    u8* unk48;
    void* unk4C;
    u8 unk50;
} SourceByteStateSetterOwnertext_003C1A40;

typedef struct TwoWordClearArgStateOwnertext_003C1A40
{
    u8 unk00[0x48];
    u32 unk48;
    u32 unk4C;
    u8 unk50;
} TwoWordClearArgStateOwnertext_003C1A40;

typedef struct IndexedRecordOwnertext_003C1A40
{
    float first;
    float second;
    u32 value08;
    u32 value0C;
    u32 value10;
    u32 value14;
    u8 pad18[0xC];
    u8 flags24;
    u8 pad25[3];
} IndexedRecordOwnertext_003C1A40;

typedef struct IndexedRecordTableOwnertext_003C1A40
{
    u8 pad00[0x460];
    IndexedRecordOwnertext_003C1A40 records[1];
} IndexedRecordTableOwnertext_003C1A40;

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C1A40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C1B60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C21B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C2260);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C2310);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C2740);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C2E70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C3010);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C37C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C3900);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C3A10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C3FC0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C45D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C46C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C4760);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C4E70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C5190);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C58C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C5AB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C5BB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C5C50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C5D60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C5F40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C6240);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C64F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C6640);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C66D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C6700);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C6770);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C6D60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C7BF0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C7CE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C7DA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C7E70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C80E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C8100);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C8150);

void func_003C8240(void* object, s32 index, u32 value)
{
    IndexedRecordTableOwnertext_003C1A40* table = (IndexedRecordTableOwnertext_003C1A40*)object;
    IndexedRecordOwnertext_003C1A40* record = &table->records[index];
    record->flags24 |= 0x10;
    record->value14 = value;
}

void func_003C8270(void* object, s32 index, u32 value)
{
    IndexedRecordTableOwnertext_003C1A40* table = (IndexedRecordTableOwnertext_003C1A40*)object;
    IndexedRecordOwnertext_003C1A40* record = &table->records[index];
    record->flags24 |= 0x08;
    record->value10 = value;
}

void func_003C82A0(void* object, s32 index, u32 value)
{
    IndexedRecordTableOwnertext_003C1A40* table = (IndexedRecordTableOwnertext_003C1A40*)object;
    IndexedRecordOwnertext_003C1A40* record = &table->records[index];
    record->flags24 |= 0x04;
    record->value0C = value;
}

void func_003C82D0(void* object, s32 index, u32 value)
{
    IndexedRecordTableOwnertext_003C1A40* table = (IndexedRecordTableOwnertext_003C1A40*)object;
    IndexedRecordOwnertext_003C1A40* record = &table->records[index];
    record->flags24 |= 0x02;
    record->value08 = value;
}

void func_003C8300(void* object, s32 index, float first, float second)
{
    IndexedRecordTableOwnertext_003C1A40* table = (IndexedRecordTableOwnertext_003C1A40*)object;
    IndexedRecordOwnertext_003C1A40* record = &table->records[index];
    record->flags24 |= 0x01;
    record->first = first;
    record->second = second;
}

void func_003C8330(void* object, s32 index)
{
    IndexedRecordTableOwnertext_003C1A40* table = (IndexedRecordTableOwnertext_003C1A40*)object;
    IndexedRecordOwnertext_003C1A40* record = &table->records[index];
    record->flags24 |= 0x20;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C8350);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C8390);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C83D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C8640);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C8680);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C86F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C8740);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C8900);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C8990);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C8A10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C8B30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C90A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C90D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C9120);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C92E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C9360);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C9480);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C9A00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C9A30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C9A70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C9DF0);

void func_003C9E60(void* object)
{
    u8* bytes = (u8*)object;

    if (bytes[0x36C] == 0)
    {
        bytes[0x36C] = 1;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C9E80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CA170);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CA1E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CA360);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CA3C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CA420);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CA540);

typedef struct Func003CA620Object
{
    char unk00[0x50];
    void* unk50;
} Func003CA620Object;

void* func_003CA620(void* object)
{
    return (char*)((Func003CA620Object*)object)->unk50 + 0x60;
}

typedef struct Func003CA630Target
{
    char unk00[0x4C];
    float unk4C;
} Func003CA630Target;

float func_003CA630(void* object)
{
    Func003CA630Target* target = (Func003CA630Target*)((Func003CA620Object*)object)->unk50;
    return target->unk4C;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CA640);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CA6D0);

typedef struct Func003CA700Target
{
    char unk00[0x2C];
    float unk2C;
} Func003CA700Target;

float func_003CA700(void* object)
{
    Func003CA700Target* target = (Func003CA700Target*)((Func003CA620Object*)object)->unk50;
    return 0.0078125f * target->unk2C;
}

void func_003CA720(void* object)
{
}

void func_003CA730(void* object)
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CA740);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CA970);

void* func_003CAA00(void* object)
{
    return (char*)((Func003CA620Object*)object)->unk50 + 0x20;
}

typedef struct Func003CAA10Target
{
    char unk00[0x57C];
    float unk57C;
} Func003CAA10Target;

float func_003CAA10(void* object)
{
    Func003CAA10Target* target = (Func003CAA10Target*)((Func003CA620Object*)object)->unk50;
    return target->unk57C;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CAA20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CAAB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CAB10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CAB30);

s32 func_003CABA0(void* object)
{
    return 3;
}

s32 func_003CABB0(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CABC0);

void func_003CAC40(void* object)
{
}

s32 func_003CAC50(void* object)
{
    return 1;
}

s32 func_003CAC60(void* object)
{
    return 3;
}

s32 func_003CAC70(void* object)
{
    return 1;
}

void func_003CAC80(void* object)
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CAC90);

s32 func_003CADE0(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CADF0);

void func_003CAE70(void* object)
{
}

s32 func_003CAE80(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CAE90);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CAF30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CAFA0);

void func_003CB000(void* object)
{
    FloatScaleStateView* state = (FloatScaleStateView*)object;
    func_003B06B0(object);
    state->unk70 = 1.0f / state->unk60 * state->unk28;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CB040);

void func_003CB0A0(void* object)
{
    FloatScaleStateView* state = (FloatScaleStateView*)object;
    func_003B06B0(object);
    state->unk60 = 1.0f / state->unk2C * state->unk28;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CB0E0);

void func_003CB140(void* object)
{
    FloatScaleStateView* state = (FloatScaleStateView*)object;
    func_003B06B0(object);
    state->unk60 = 1.0f / state->unk2C * state->unk28;
}

void func_003CB180(void* object)
{
}

s32 func_003CB190(void* object)
{
    return 1;
}

s32 func_003CB1A0(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CB1B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CB1E0);

s32 func_003CB210(void* object)
{
    return 3;
}

s32 func_003CB220(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CB230);

s32 func_003CB380(void* object)
{
    return 1;
}

/** Store 0x1 at receiver offset 0x528. */
void func_003CB390(void* object)
{
    ConstantByteSetterOwnertext_003C1A40* receiver = (ConstantByteSetterOwnertext_003C1A40*)object;
    receiver->unk528 = 0x1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CB3A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CB450);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CB530);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CB560);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CB590);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CB600);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CB670);

void func_003CB6E0(void* object)
{
}

s32 func_003CB6F0(void* object)
{
    return 3;
}

void func_003CB700(void* object)
{
}

s32 func_003CB710(void* object)
{
    return 1;
}

void func_003CB720(void* object)
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CB730);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CB7D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CB860);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CB8F0);

s32 func_003CB990(void* object)
{
    return 3;
}

void func_003CB9A0(u8* object)
{
    *(u32*)(object + 0x44) = 0;
}

float func_003CB9B0(void* object)
{
    return 1.0f;
}

s32 func_003CB9C0(void* object)
{
    return 1;
}

s32 func_003CB9D0(void* object)
{
    return 3;
}

void func_003CB9E0(u8* object)
{
    *(u32*)(object + 0x44) = 0;
}

float func_003CB9F0(void* object)
{
    return 1.0f;
}

s32 func_003CBA00(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CBA10);

void func_003CBE90(u8* object, u32 first, u32 second)
{
    *(u32*)(object + 0xB0) = first;
    *(u32*)(object + 0xB4) = second;
}

void func_003CBEA0(u8* object)
{
    *(u32*)(object + 0xB0) = 0;
    *(u32*)(object + 0xB4) = 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CBEB0);

s32 func_003CC090(void* object)
{
    return 1;
}

s32 func_003CC0A0(void* object)
{
    return 3;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CC0B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CCF20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CD610);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CD880);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CD950);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CD9B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CDA20);

s32 func_003CDEB0(void* object)
{
    return 1;
}

s32 func_003CDEC0(void* object)
{
    return 3;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CDED0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CED40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CF430);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CF6A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CF770);

void func_003CFE40(void* object, u8* first, void* second)
{
    SourceByteStateSetterOwnertext_003C1A40* receiver = (SourceByteStateSetterOwnertext_003C1A40*)object;
    receiver->unk48 = first;
    receiver->unk4C = second;
    receiver->unk50 = receiver->unk48[0] == 1;
}

void func_003CFE60(void* object, s32 enabled)
{
    TwoWordClearArgStateOwnertext_003C1A40* receiver = (TwoWordClearArgStateOwnertext_003C1A40*)object;
    receiver->unk48 = 0;
    receiver->unk4C = 0;

    if (enabled)
    {
        receiver->unk50 = 1;
    }
    else
    {
        receiver->unk50 = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CFE90);

void func_003D0560(void* object, u8* first, void* second)
{
    SourceByteStateSetterOwnertext_003C1A40* receiver = (SourceByteStateSetterOwnertext_003C1A40*)object;
    receiver->unk48 = first;
    receiver->unk4C = second;
    receiver->unk50 = receiver->unk48[0] == 1;
}

void func_003D0580(void* object, s32 enabled)
{
    TwoWordClearArgStateOwnertext_003C1A40* receiver = (TwoWordClearArgStateOwnertext_003C1A40*)object;
    receiver->unk48 = 0;
    receiver->unk4C = 0;

    if (enabled)
    {
        receiver->unk50 = 1;
    }
    else
    {
        receiver->unk50 = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003D05B0);

void func_003D0C80(void* object, u8* first, void* second)
{
    SourceByteStateSetterOwnertext_003C1A40* receiver = (SourceByteStateSetterOwnertext_003C1A40*)object;
    receiver->unk48 = first;
    receiver->unk4C = second;
    receiver->unk50 = receiver->unk48[0] == 1;
}

void func_003D0CA0(void* object, s32 enabled)
{
    TwoWordClearArgStateOwnertext_003C1A40* receiver = (TwoWordClearArgStateOwnertext_003C1A40*)object;
    receiver->unk48 = 0;
    receiver->unk4C = 0;

    if (enabled)
    {
        receiver->unk50 = 1;
    }
    else
    {
        receiver->unk50 = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003D0CD0);

void func_003D1360(void* object, u8* first, void* second)
{
    SourceByteStateSetterOwnertext_003C1A40* receiver = (SourceByteStateSetterOwnertext_003C1A40*)object;
    receiver->unk48 = first;
    receiver->unk4C = second;
    receiver->unk50 = receiver->unk48[0] == 1;
}

void func_003D1380(void* object, s32 enabled)
{
    TwoWordClearArgStateOwnertext_003C1A40* receiver = (TwoWordClearArgStateOwnertext_003C1A40*)object;
    receiver->unk48 = 0;
    receiver->unk4C = 0;

    if (enabled)
    {
        receiver->unk50 = 1;
    }
    else
    {
        receiver->unk50 = 0;
    }
}

s32 func_003D13B0(void* object)
{
    return 0;
}

void func_003D13C0(void* object)
{
}

float func_003D13D0(void* object)
{
    return 100.0f;
}

void func_003D13E0(void* object)
{
}

void func_003D13F0(void* object)
{
}

void func_003D1400(void* object)
{
}

void func_003D1410(void* object)
{
}

void func_003D1420(void* object)
{
}

void func_003D1430(void* object)
{
}

void func_003D1440(void* object)
{
}

s32 func_003D1450(void* object)
{
    return 0;
}

void func_003D1460(void* object)
{
}

void func_003D1470(void* object)
{
}

void func_003D1480(void* object)
{
}

s32 func_003D1490(void* object)
{
    return 0;
}

void func_003D14A0(void* object)
{
}

void func_003D14B0(void* object)
{
}

void func_003D14C0(void* object)
{
}

void func_003D14D0(void* object)
{
}

void func_003D14E0(void* object)
{
}

s32 func_003D14F0(void* object)
{
    return 0;
}

void func_003D1500(void* object)
{
}

s32 func_003D1510(void* object)
{
    return 0;
}

void func_003D1520(void* object)
{
}

float func_003D1530(void* object)
{
    return 0.0f;
}

void func_003D1540(void* object)
{
}

void func_003D1550(void* object)
{
}

s32 func_003D1560(void* object)
{
    return 0;
}

void func_003D1570(void* object)
{
}

s32 func_003D1580(void* object)
{
    return 0;
}

void func_003D1590(void* object)
{
}

float func_003D15A0(void* object)
{
    return 0.0f;
}

s32 func_003D15B0(void* object)
{
    return 0;
}

void func_003D15C0(void* object)
{
}

float func_003D15D0(void* object)
{
    return 100.0f;
}

void func_003D15E0(void* object)
{
}

void func_003D15F0(void* object)
{
}

void func_003D1600(void* object)
{
}

void func_003D1610(void* object)
{
}

void func_003D1620(void* object)
{
}

void func_003D1630(void* object)
{
}

void func_003D1640(void* object)
{
}

s32 func_003D1650(void* object)
{
    return 0;
}

void func_003D1660(void* object)
{
}

void func_003D1670(void* object)
{
}

void func_003D1680(void* object)
{
}

s32 func_003D1690(void* object)
{
    return 0;
}

void func_003D16A0(void* object)
{
}

void func_003D16B0(void* object)
{
}

void func_003D16C0(void* object)
{
}

void func_003D16D0(void* object)
{
}

void func_003D16E0(void* object)
{
}

s32 func_003D16F0(void* object)
{
    return 0;
}

void func_003D1700(void* object)
{
}

s32 func_003D1710(void* object)
{
    return 0;
}

void func_003D1720(void* object)
{
}

float func_003D1730(void* object)
{
    return 0.0f;
}

void func_003D1740(void* object)
{
}

void func_003D1750(void* object)
{
}

s32 func_003D1760(void* object)
{
    return 0;
}

void func_003D1770(void* object)
{
}

s32 func_003D1780(void* object)
{
    return 0;
}

void func_003D1790(void* object)
{
}

float func_003D17A0(void* object)
{
    return 0.0f;
}

s32 func_003D17B0(void* object)
{
    return 0;
}

void func_003D17C0(void* object)
{
}

float func_003D17D0(void* object)
{
    return 100.0f;
}

void func_003D17E0(void* object)
{
}

void func_003D17F0(void* object)
{
}

void func_003D1800(void* object)
{
}

void func_003D1810(void* object)
{
}

void func_003D1820(void* object)
{
}

void func_003D1830(void* object)
{
}

void func_003D1840(void* object)
{
}

s32 func_003D1850(void* object)
{
    return 0;
}

void func_003D1860(void* object)
{
}

void func_003D1870(void* object)
{
}

void func_003D1880(void* object)
{
}

s32 func_003D1890(void* object)
{
    return 0;
}

void func_003D18A0(void* object)
{
}

void func_003D18B0(void* object)
{
}

void func_003D18C0(void* object)
{
}

void func_003D18D0(void* object)
{
}

void func_003D18E0(void* object)
{
}

s32 func_003D18F0(void* object)
{
    return 0;
}

void func_003D1900(void* object)
{
}

s32 func_003D1910(void* object)
{
    return 0;
}

void func_003D1920(void* object)
{
}

float func_003D1930(void* object)
{
    return 0.0f;
}

void func_003D1940(void* object)
{
}

void func_003D1950(void* object)
{
}

s32 func_003D1960(void* object)
{
    return 0;
}

void func_003D1970(void* object)
{
}

s32 func_003D1980(void* object)
{
    return 0;
}

void func_003D1990(void* object)
{
}

float func_003D19A0(void* object)
{
    return 0.0f;
}

s32 func_003D19B0(void* object)
{
    return 0;
}

void func_003D19C0(void* object)
{
}

float func_003D19D0(void* object)
{
    return 100.0f;
}

void func_003D19E0(void* object)
{
}

void func_003D19F0(void* object)
{
}

void func_003D1A00(void* object)
{
}

void func_003D1A10(void* object)
{
}

void func_003D1A20(void* object)
{
}

void func_003D1A30(void* object)
{
}
