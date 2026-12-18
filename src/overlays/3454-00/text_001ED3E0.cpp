#include "include_asm.h"
#include "overlays/3454-00/text_001ED3E0.h"
#include "overlays/lib/clip_region.h"

void* func_001F30E0(void* object);

void func_4D00B0(void* object);

typedef struct StateEntryF5E10
{
    u8 unk00[4];
    u8 unk04;
    u8 unk05[7];
} StateEntryF5E10;

struct StateF5E10
{
    u8 unk0000[0x3000];
    StateEntryF5E10 entries[4];
};

struct StateF5E60
{
    u8 unk0000[0x2F90];
    s32 unk2F90;
    s32 unk2F94;
    u8 unk2F98[0xC];
    s32 unk2FA4;
    u8 unk2FA8[0xC];
    s32 unk2FB4;
    u8 unk2FB8[0xC];
    s32 unk2FC4;
    s32 unk2FC8;
    u8 unk2FCC[8];
    s32 unk2FD4;
};

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001ED3E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001EE070);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001EE5A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F2470);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F24C0);

void func_001F2520(CachedDescriptorF2520* cache, DescriptorF2520* descriptor)
{
    cache->descriptor = descriptor;
    cache->unk04 = descriptor->unk06;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F2530);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F25D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F2610);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F2740);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F27E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F28C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F2960);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F2A00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F2A80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F2D00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F2D40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F3050);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F30E0);

void func_001F3300(void* object)
{
    func_001F30E0(object);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F3320);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F3440);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F34C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F5C00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F5C70);

RecordF5C* func_001F5CD0(RecordF5C* record, void* value)
{
    record->unk0C = value;
    return record;
}

RecordF5C* func_001F5CE0(RecordF5C* record)
{
    record->unk00 = -1;
    record->unk04 = -1;
    record->unk08 = -1;
    record->unk0C = 0;
    return record;
}

RecordF5C* func_001F5D00(RecordF5C* record, void* value)
{
    record->unk0C = value;
    return record;
}

RecordF5C* func_001F5D10(RecordF5C* record)
{
    record->unk00 = -1;
    record->unk04 = -1;
    record->unk08 = -1;
    record->unk0C = 0;
    return record;
}

RecordF5C* func_001F5D30(RecordF5C* record)
{
    return record;
}

RecordF5C* func_001F5D40(RecordF5C* record, void* value)
{
    record->unk0C = value;
    return record;
}

RecordF5C* func_001F5D50(RecordF5C* record)
{
    record->unk00 = -1;
    record->unk04 = -1;
    record->unk08 = -1;
    record->unk0C = 0;
    return record;
}

RecordF5C* func_001F5D70(RecordF5C* record, void* value)
{
    record->unk0C = value;
    return record;
}

RecordF5C* func_001F5D80(RecordF5C* record)
{
    record->unk00 = -1;
    record->unk04 = -1;
    record->unk08 = -1;
    record->unk0C = 0;
    return record;
}

RecordF5C* func_001F5DA0(RecordF5C* record, void* value)
{
    record->unk0C = value;
    return record;
}

RecordF5C* func_001F5DB0(RecordF5C* record)
{
    record->unk00 = -1;
    record->unk04 = -1;
    record->unk08 = -1;
    record->unk0C = 0;
    return record;
}

RecordF5C* func_001F5DD0(RecordF5C* record)
{
    return record;
}

RecordF5C* func_001F5DE0(RecordF5C* record, void* value)
{
    record->unk0C = value;
    return record;
}

RecordF5C* func_001F5DF0(RecordF5C* record)
{
    record->unk00 = -1;
    record->unk04 = -1;
    record->unk08 = -1;
    record->unk0C = 0;
    return record;
}

void func_001F5E10(StateF5E10* state)
{
    state->entries[0].unk04 = 0;
    state->entries[1].unk04 = 0;
    state->entries[2].unk04 = 0;
    state->entries[3].unk04 = 0;
}

RecordF5C* func_001F5E30(RecordF5C* record, void* value)
{
    record->unk0C = value;
    return record;
}

RecordF5C* func_001F5E40(RecordF5C* record)
{
    record->unk00 = -1;
    record->unk04 = -1;
    record->unk08 = -1;
    record->unk0C = 0;
    return record;
}

void func_001F5E60(StateF5E60* state)
{
    state->unk2F90 = 0;
    state->unk2F94 = 0;
    state->unk2FA4 = 0;
    state->unk2FB4 = 0;
    state->unk2FC4 = 0;
    state->unk2FC8 = 0;
    state->unk2FD4 = -1;
}

RecordF5C* func_001F5E90(RecordF5C* record, void* value)
{
    record->unk0C = value;
    return record;
}

RecordF5C* func_001F5EA0(RecordF5C* record, void* value)
{
    record->unk0C = value;
    return record;
}

RecordF5C* func_001F5EB0(RecordF5C* record)
{
    record->unk00 = -1;
    record->unk04 = -1;
    record->unk08 = -1;
    record->unk0C = 0;
    return record;
}

RecordF5C* func_001F5ED0(RecordF5C* record)
{
    record->unk00 = -1;
    record->unk04 = -1;
    record->unk08 = -1;
    record->unk0C = 0;
    return record;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F5EF0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F60C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F6110);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F6160);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F6470);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F64D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F6570);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F6660);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F6880);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F6910);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F6980);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F7220);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F7380);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F76C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F77A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F7840);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F81B0);

void func_001F84D0(u8* object)
{
    object[0x64] = 1;
    *(volatile u32*)0x10009020 = *(u32*)(object + 0x9C);
    *(volatile u32*)0x10009010 = *(u32*)(object + 0xA0);
    *(volatile u32*)0x1000E010 = 2;
    *(volatile u32*)0x10009000 = 0x101;
}

void func_001F8510(void* object)
{
    func_4D00B0(object);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F8530);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F8560);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F8B70);

/** @brief Free the packet storage unless it is borrowed. */
LibPacketBuffer::~LibPacketBuffer()
{
    if (!unk14)
    {
        delete unk04;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F8D00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F8E00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F8EE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F8F80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F9740);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F9DE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001FA0A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001FA0C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001FA0F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001FA150);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001FA940);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001FA9F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001FAC70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001FB9F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001FBBC0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001FBCC0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001FBD50);

