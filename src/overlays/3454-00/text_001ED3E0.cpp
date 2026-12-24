#include "include_asm.h"
#include "overlays/3454-00/text_001ED3E0.h"
#include "overlays/lib/clip_region.h"
#include "overlays/1067-00/actor_commands.h"
#include "main/object.h"
#include "overlays/3454-00/battle_data.h"
#include "main/release_queue.h"
#include "main/resident_data.h"
#include "main/dma_queue.h"
#include "main/main.h"
#include "main/packet.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/3454-00/battle_objects.h"

void* func_001F30E0(void* object);

void func_4D00B0(void* object);

struct StateEntryF5E10
{
    u8 unk00[4];
    u8 unk04;
    u8 unk05[7];
};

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

struct Battle1F2470Object;

struct Battle1F2470Object2
{
    Battle1F2470Object* unk00;
    s32 unk04;
};

struct Battle1F2470Object3
{
    s32 unk00;
    u8 unk04[0x4];
};

struct Battle1F2470Object
{
    u8 unk00[0xC];
    Battle1F2470Object3 unk0c[1];
};

s32 func_001F2470(Battle1F2470Object2* self, s32 value)
{
    Battle1F2470Object* target = self->unk00;

    if (target == 0)
    {
        return -1;
    }

    if (value < 0 || value >= self->unk04)
    {
        return -1;
    }

    return target->unk0c[value].unk00;
}

s32 func_001F24C0(BattleIndexedData* self, s32 index)
{
    BattleIndexedDataBlock* block = self->block;

    if (block == 0)
    {
        return 0;
    }

    if (index < 0 || index >= self->count)
    {
        return 0;
    }

    s32 offset = block->entries[index].offset;

    if (offset == 0)
    {
        return 0;
    }

    return (s32)block + offset;
}

void func_001F2520(CachedDescriptorF2520* cache, DescriptorF2520* descriptor)
{
    cache->descriptor = descriptor;
    cache->unk04 = descriptor->unk06;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F2530);

void func_001F25D0(s32 value)
{
    s32 result = (s32)memalign(0x40, value);

    if (result != 0)
    {
        free((void*)result);
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F2610);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F2740);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F27E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F28C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F2960);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F2A00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F2A80);

struct Battle1F2D00Object
{
    u8 unk00[0x4];
    void* unk04;
};

void func_001F2D00(Battle1F2D00Object* self)
{
    resident_queue_allocation_release((ResidentReleaseQueues*)g_resident_release_queues, self->unk04);
    resident_queue_allocation_release((ResidentReleaseQueues*)g_resident_release_queues, self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F2D40);

struct Battle1F3050Object
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
};

extern u8 D_15E880[];
extern u8 D_15E8FC[];
extern u8 D_15C470[];
extern u8 D_15C4EC[];

void func_001FEE00(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_001F3050(Battle1F3050Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15E880;
        self->unkd0 = (s32)D_15E8FC;

        if (self != 0)
        {
            self->unk00 = (s32)D_15C470;
            self->unkd0 = (s32)D_15C4EC;
            func_001FEE00(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F30E0);

void func_001F3300(void* object)
{
    func_001F30E0(object);
}

class Battle1F3320Object;

struct Battle1F3320Object2
{
    s32 unk00;
    u8 unk04[0x20];
    s32 unk24[2];
    s32 unk2c[2];
    Battle1F3320Object* unk34;
};

class Battle1F3320Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

extern u8 D_15BEE0[];
extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_001F3320(Battle1F3320Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15BEE0;

        for (s32 i = 0; i < 2; i++)
        {
            void* value24 = (void*)self->unk24[i];

            if (value24 != 0)
            {
                resident_enqueue_object((ResidentReleaseQueues*)g_resident_release_queues, value24);
            }

            void* value2c = (void*)self->unk2c[i];

            if (value2c != 0)
            {
                resident_enqueue_object((ResidentReleaseQueues*)g_resident_release_queues, value2c);
            }
        }

        Battle1F3320Object* target = self->unk34;

        if (target != 0)
        {
            lib_object_detach_owner(target);
            self->unk34->func_slot10();
            self->unk34 = 0;
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_15BE60;
            lib_object_detach_owner(self);

            if (self != 0)
            {
                self->unk00 = (s32)D_15BE50;

                if (self != 0)
                {
                    self->unk00 = (s32)D_15BE40;
                }
            }
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle1F3440Object
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    s32 unk34;
    s32 unk38;
};

extern u8 D_15BE40[];
extern u8 D_15BE50[];
extern u8 D_15BE60[];
extern u8 D_15BEE0[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_001F3440(Battle1F3440Object* self)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_15BE50;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_15BE60;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15BEE0;
    self->unk14 = 0;
    self->unk18 = 0;
    self->unk1c = 0;
    self->unk20 = 0;
    self->unk24 = 0;
    self->unk2c = 0;
    self->unk28 = 0;
    self->unk30 = 0;
    self->unk34 = 0;
    self->unk38 = 0;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F34C0);

struct Battle1F5C00Object
{
    s32 unk00;
};

extern u8 D_16A770[];
extern u8 D_15F780[];

struct Battle2A8300Object2;

void* func_002A8300(Battle2A8300Object2* self, s16 value);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_001F5C00(Battle1F5C00Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16A770;

        if (self != 0)
        {
            self->unk00 = (s32)D_15F780;
            func_002A8300((Battle2A8300Object2*)self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle1F5C70Object
{
    s32 unk00;
};

extern u8 D_15F780[];

void* func_002A8300(Battle2A8300Object2* self, s16 value);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_001F5C70(Battle1F5C70Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15F780;
        func_002A8300((Battle2A8300Object2*)self, 0);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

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

struct Battle1F60C0Object
{
    u8 unk00[0x28];
    void* unk28;
    u8 unk2c[0x1C];
    void* unk48;
};

struct Battle1F60C0Object2
{
    u8 unk00[0x68];
    s32 unk68[1];
};

class BattleActor;

s32 func_002AD020(BattleActor* self, void* object);

void func_001F60C0(Battle1F60C0Object2* value, s32 value2)
{
    s32 state = value2 * 4;
    Battle1F60C0Object* target = (Battle1F60C0Object*)(state + (s32)value);
    value->unk68[value2] = func_002AD020((BattleActor*)target->unk48, target->unk28);
}

struct Battle1F6110Object
{
    u8 unk00[0x28];
    s32 unk28[8];
    s32 unk48[8];
    s32 unk68[1];
};

s32 func_002AD100(BattleActor* self, void* object);

void func_001F6110(Battle1F6110Object* value, s32 value2)
{
    value->unk68[value2] = func_002AD100((BattleActor*)value->unk48[value2], (void*)value->unk28[value2]);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F6160);

struct Battle1F6470Object
{
    u8 unk00[0x14];
    s32 unk14;
    u8 unk18[0x10];
    s32 unk28[4];
    s32 unk38[4];
    s32 unk48[12];
    float unk78[1];
};

void func_001F6470(Battle1F6470Object* self, s32 value, s32 value2, s32 value3, float amount)
{
    s32 value14 = self->unk14;

    if (value14 < 4)
    {
        self->unk28[value14] = value2;
        self->unk38[self->unk14] = value3;
        self->unk48[self->unk14] = value;
        self->unk78[self->unk14] = amount;
        self->unk14++;
    }
}

struct Battle1F64D0Object
{
    s32 unk00;
};

extern u8 D_15BF40[];
extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_001F64D0(Battle1F64D0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15BF40;
        BattleData_18* target = D_1B6468->unk18;
        target->unk1e0--;

        if (self != 0)
        {
            self->unk00 = (s32)D_15BE60;
            lib_object_detach_owner(self);

            if (self != 0)
            {
                self->unk00 = (s32)D_15BE50;

                if (self != 0)
                {
                    self->unk00 = (s32)D_15BE40;
                }
            }
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle1F6570Object
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    u8 unk24[0x4];
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3c;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    s32 unk4c;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5c;
    s32 unk60;
    s32 unk64;
    s32 unk68;
    s32 unk6c;
    s32 unk70;
    s32 unk74;
    s32 unk78;
    s32 unk7c;
    s32 unk80;
    s32 unk84;
    s8 unk88;
    s8 unk89;
    s8 unk8a;
    s8 unk8b;
};

extern u8 D_15BE40[];
extern u8 D_15BE50[];
extern u8 D_15BE60[];
extern u8 D_15BF40[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_001F6570(Battle1F6570Object* self)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_15BE50;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_15BE60;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15BF40;
    self->unk14 = 0;
    self->unk18 = 0;
    self->unk1c = 0;
    self->unk20 = 0;
    self->unk28 = 0;
    self->unk38 = 0;
    self->unk48 = 0;
    self->unk58 = 0;
    self->unk68 = -1;
    self->unk78 = 0;
    self->unk2c = 0;
    self->unk3c = 0;
    self->unk4c = 0;
    self->unk5c = 0;
    self->unk6c = -1;
    self->unk7c = 0;
    self->unk30 = 0;
    self->unk40 = 0;
    self->unk50 = 0;
    self->unk60 = 0;
    self->unk70 = -1;
    self->unk80 = 0;
    self->unk34 = 0;
    self->unk44 = 0;
    self->unk54 = 0;
    self->unk64 = 0;
    self->unk74 = -1;
    self->unk84 = 0;
    self->unk88 = 0;
    self->unk89 = 0;
    self->unk8a = 0;
    self->unk8b = 0;
    BattleData_18* target = D_1B6468->unk18;
    target->unk1e0++;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F6660);

struct Battle1F6880Object
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x24];
    s8 unke0;
    u8 unke1[0x1F];
    s32 unk100;
    s32 unk104;
    s32 unk108;
    float unk10c;
    float unk110;
    s32 unk114;
    float unk118;
    s32 unk11c;
    u8 unk120[0x2];
    s8 unk122;
};

extern s32 D_3DC1C0[];

void func_001F6880(Battle1F6880Object* self, s32 value)
{
    self->unke0 = 3;
    self->unk122 = 1;
    self->unkb8 = 0;
    self->unk100 = value;
    self->unk108 = 0;

    if (value == 3)
    {
        self->unk10c = -6.0f;
        self->unk110 = 1.75f;
        self->unk114 = 0x3FD33333;
    }
    else
    {
        self->unk10c = 64.0f;
        self->unk114 = *(s32*)&self->unk110 = 0x3FB33333;
    }

    self->unk118 = -500.0f;
    self->unk11c = D_3DC1C0[value];

    if (value == 3)
    {
        self->unk104 = 0;
    }
}

struct Battle1F6910Object
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x24];
    s8 unke0;
    u8 unke1[0x1F];
    s32 unk100;
    s32 unk104;
    s32 unk108;
    float unk10c;
    s32 unk110;
    s32 unk114;
    s32 unk118;
    s32 unk11c;
};

void func_001F6910(Battle1F6910Object* self, s32 value)
{
    self->unke0 = 0;
    self->unkb8 = 0;
    self->unk100 = value;
    self->unk108 = 0;
    self->unk10c = -18.0f;
    self->unk110 = 0x3FD9999A;
    self->unk114 = 0x3FD9999A;
    self->unk118 = 0;

    if (value == 0)
    {
        self->unk104 = 0x3D;
        self->unk11c = 0x80788068;
        return;
    }

    self->unk104 = 60;
    self->unk11c = 0x80102C80;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F6980);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F7220);

class Battle1F7380Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0xB4];
    float unkb8;
    u8 unkbc[0x2];
    s8 unkbe;
    u8 unkbf[0x21];
    u8 unke0;
    u8 unke1;
    u8 unke2[0x6];
    void* unke8;
    u8 unkec[0x14];
    s32 unk100;
    u8 unk104[0x14];
    float unk118;
    u8 unk11c[0x4];
    u8 unk120;
    u8 unk121;
};

struct Battle220840Object;

s32 func_00220840(Battle220840Object* self, s32 value);

float func_001FED80(void* object0, float value1, float value2, float value3);

void operator delete(void* object);

float func_001F6660(void* object0);

void func_001F7220(void* object0);

void func_001F7380(Battle1F7380Object* self)
{
    BattleData_68* target = D_1B6468->unk68;
    u8 value1 = target->unk01;
    float value58 = D_1B6468->unk58;

    if (value1 >= 9)
    {
        self->unk120 = 1;
        goto block_34;
    }

    if (!(target->unk02 & 9))
    {
        u8 valuee0 = self->unke0;

        switch (valuee0)
        {
            case 0:
                self->unkb8 = 0.0f;

                if (self->unk100 == 0)
                {
                    func_00220840((Battle220840Object*)D_1B6468, 4);
                }
                else
                {
                    func_00220840((Battle220840Object*)D_1B6468, 2);
                }

                self->unke0++;
            case 1:
                float scale = self->unkb8 + 0.2f * value58;
                self->unkb8 = scale;

                if (!(scale < 1.0f))
                {
                    self->unkb8 = 1.0f;
                    self->unke0++;
                }

                break;
            case 3:
                if (self->unk121 == 0)
                {
                    if (self->unke1 == 0xFF)
                    {
                        goto block_16;
                    }
                }
                else
                {
                block_16:

                    if (self->unk100 == 3)
                    {
                        func_00220840((Battle220840Object*)D_1B6468, 3);
                    }

                    self->unke0++;
                }

                break;
            case 4:
                float scale2 = self->unkb8 + 0.1f * value58;
                self->unkb8 = scale2;

                if (!(scale2 < 1.0f))
                {
                    self->unkb8 = 1.0f;
                }

                float result = func_001FED80(self, 6.0f, self->unk118, 0.0f);
                self->unk118 = result;

                if (!(result < 0.0f) && !(self->unkb8 < 1.0f))
                {
                    self->unke0++;
                }

                break;
            case 5:
                if (value1 >= 8)
                {
                    self->unke0 = valuee0 + 1;
                }

                break;
            case 6:
                float scale3 = self->unkb8 - 0.06f * value58;
                self->unkb8 = scale3;

                if (scale3 <= 0.0f)
                {
                    self->unkb8 = 0.0f;
                }

                float result2 = func_001FED80(self, 7.0f, self->unk118, 500.0f);
                self->unk118 = result2;

                if (!(result2 < 500.0f) && self->unkb8 <= 0.0f)
                {
                    self->unke0++;
                }

                break;
            default:
                self->unkb8 = 0.0f;
                self->unk120 = 1;
                break;
        }

    block_34:

        if (self->unk120 != 0)
        {
            operator delete(self->unke8);
            self->unke8 = 0;
            self->unkbe = 0;
            lib_object_detach_owner(self);
            self->func_slot10();
            return;
        }

        if (self->unke0 >= 3)
        {
            func_001F6660(self);
        }
    }

    if (!(self->unkb8 <= 0.0f))
    {
        func_001F7220(self);
        self->unkbe = 1;
        return;
    }

    self->unkbe = 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F76C0);

struct Battle1F77A0Object
{
    s32 unk00;
    u8 unk04[0x61];
    s8 unk65;
    u8 unk66[0x6];
    s16 unk6c;
    u8 unk6e[0x4A];
    s32 unkb8;
    u8 unkbc[0x14];
    s32 unkd0;
    u8 unkd4[0xC];
    s8 unke0;
    s8 unke1;
    s8 unke2;
    u8 unke3[0x1D];
    s32 unk100;
    u8 unk104[0x1C];
    s8 unk120;
    s8 unk121;
    s8 unk122;
};

void func_001FEF40(void* object0);

extern u8 D_15BCA0[];

extern u8 D_15C470[];
extern u8 D_15C4EC[];
extern u8 D_15BF60[];
extern u8 D_15BFDC[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_001F77A0(Battle1F77A0Object* self)
{
    func_001FEF40(self);
    self->unkd0 = (s32)D_15BCA0;
    self->unk00 = (s32)D_15C470;
    self->unkd0 = (s32)D_15C4EC;
    self->unk65 = 1;
    self->unk00 = (s32)D_15BF60;
    self->unkd0 = (s32)D_15BFDC;
    self->unk6c = 0x4018;
    self->unke0 = 0;
    self->unke1 = 0;
    self->unke2 = 0;
    self->unkb8 = 0;
    self->unk100 = 0;
    self->unk120 = 0;
    self->unk121 = 0;
    self->unk122 = 0;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F7840);

class Battle1F81B0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0xB4];
    float unkb8;
    u8 unkbc[0x2];
    s8 unkbe;
    u8 unkbf[0x21];
    u8 unke0;
    u8 unke1[0x17];
    s32 unkf8;
    u8 unkfc[0x8];
    float unk104;
    float unk108;
    u8 unk10c;
};

s32 func_00220840(Battle220840Object* self, s32 value);

void func_001F7840(void* object0);

void func_001F81B0(Battle1F81B0Object* self)
{
    BattleData_68* target = D_1B6468->unk68;
    float value58 = D_1B6468->unk58;
    u8 value1 = target->unk01;

    if (value1 >= 5)
    {
        self->unk10c = 1;
        goto block_25;
    }

    if (!(target->unk02 & 9))
    {
        u8 valuee0 = self->unke0;

        switch (valuee0)
        {
            case 0:
                self->unkb8 = 0.0f;
                self->unk104 = 0.0f;
                self->unk108 = 0.0f;
                self->unke0++;
                self->unkf8 = 0x3A;
            case 1:
                float scale = self->unk108 + value58;
                self->unk108 = scale;

                if (!(scale < 30.0f))
                {
                    func_00220840((Battle220840Object*)D_1B6468, 0);
                    self->unk108 = 0.0f;
                    self->unke0++;
                }

                break;
            case 2:
                float scale2 = self->unkb8 + 0.2f * value58;
                self->unkb8 = scale2;

                if (!(scale2 < 1.0f))
                {
                    self->unkb8 = 1.0f;
                }

                float scale3 = self->unk104 + 0.25f * value58;
                self->unk104 = scale3;

                if (!(scale3 <= 2.2f))
                {
                    self->unke0++;
                }

                break;
            case 3:
                float scale4 = self->unk104 - 0.18f * value58;
                self->unk104 = scale4;

                if (scale4 <= 1.9f)
                {
                    self->unk104 = 1.9f;
                    self->unke0++;
                }

                break;
            case 4:
                if (value1 >= 3)
                {
                    self->unke0 = valuee0 + 1;
                }

                break;
            case 5:
                self->unkb8 = 0.5f;
                self->unk104 = 7.6f;
                self->unk108 = 0.0f;
                self->unke0++;
                self->unkf8 = 0x3B;
                func_00220840((Battle220840Object*)D_1B6468, 1);
                break;
            case 6:
                float scale5 = self->unkb8 + 0.2f * value58;
                self->unkb8 = scale5;

                if (!(scale5 < 1.0f))
                {
                    self->unkb8 = 1.0f;
                }

                float scale6 = self->unk104 - 0.6f * value58;
                self->unk104 = scale6;

                if (scale6 <= 2.8f)
                {
                    self->unk104 = 2.8f;
                    self->unke0++;
                }

                break;
            default:
                float scale7 = self->unk108 + value58;
                self->unk108 = scale7;

                if (!(scale7 < 55.0f))
                {
                    self->unk108 = 0.0f;
                    self->unkb8 = 0.0f;
                    self->unk10c = 1;
                    self->unke0++;
                }

                break;
        }

    block_25:

        if (self->unk10c != 0)
        {
            self->unkbe = 0;
            lib_object_detach_owner(self);
            self->func_slot10();
            return;
        }
    }

    if (!(self->unkb8 <= 0.0f))
    {
        func_001F7840(self);
        self->unkbe = 1;
        return;
    }

    self->unkbe = 0;
}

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

void func_001F8530(s32 value)
{
    s32 state = value;

    if (value != 0)
    {
        state += 0x90;
    }

    resident_dma_queue_push((ResidentDmaQueue*)g_vif1_dma_queue, (DmaSubmission*)state);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F8560);

class Battle1F8B70Object;

struct Battle1F8B70Object2
{
    s32 unk00;
    u8 unk04[0x88];
    s32 unk8c;
    s32 unk90;
    u8 unk94[0x4];
    Battle1F8B70Object* unk98;
};

struct Battle1F8B70ObjectBase
{
    u8 unk00[0x18];
};

class Battle1F8B70Object : public Battle1F8B70ObjectBase
{
public:
    virtual void func_slot08(s32 value0);
};

extern u8 D_15C080[];
extern u8 D_15C0F4[];
extern u8 D_178A90[];
extern u8 D_15BCE0[];
extern u8 D_15BCB0[];
extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_001F8B70(Battle1F8B70Object2* self, s16 value)
{
    s32 state;

    if (self != 0)
    {
        self->unk00 = (s32)D_15C080;
        self->unk90 = (s32)D_15C0F4;
        Battle1F8B70Object* target = self->unk98;

        if (target != 0)
        {
            target->func_slot08(1);
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_178A90;
            s32 value8c = self->unk8c;
            s32 state2 = g_active_layer_mask;
            state = ~value8c;
            self->unk8c = value8c & state;
            g_active_layer_mask &= state;

            if (state2 != g_active_layer_mask)
            {
                g_layer_mask_changed = 1;
            }

            if (self != 0)
            {
                self->unk00 = (s32)D_15BCE0;

                if (self != 0)
                {
                    self->unk00 = (s32)D_15BCB0;

                    if (self != 0)
                    {
                        self->unk00 = (s32)D_15BE60;
                        lib_object_detach_owner(self);

                        if (self != 0)
                        {
                            self->unk00 = (s32)D_15BE50;

                            if (self != 0)
                            {
                                self->unk00 = (s32)D_15BE40;
                            }
                        }
                    }
                }
            }
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/** @brief Free the packet storage unless it is borrowed. */
LibPacketBuffer::~LibPacketBuffer()
{
    if (!unk14)
    {
        delete unk04;
    }
}

struct Battle1F8D00Object;

struct Battle1F8D00Object2
{
    s32 unk00;
    u8 unk04[0xB];
    s8 unk0f;
    u8 unk10[0x50];
    s8 unk60;
    s8 unk61;
    u8 unk62[0x1];
    s8 unk63;
    u8 unk64[0x1];
    s8 unk65;
    s8 unk66;
    u8 unk67[0x1];
    s8 unk68;
    s8 unk69;
    s16 unk6a;
    s16 unk6c;
    u8 unk6e[0x12];
    s32 unk80;
    u8 unk84[0x4];
    s32 unk88;
    s32 unk8c;
    s32 unk90;
    u8 unk94[0x4];
    Battle1F8D00Object* unk98;
    u8 unk9c[0xC];
    s64 unka8;
};

struct Battle1F8D00Object
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0xD];
    s8 unk15;
    u8 unk16[0x2];
    s32 unk18;
};

void func_004E0FC0(void* object0);

extern u8 D_178A90[];
extern u8 D_15BC70[];
extern u8 D_15C080[];
extern u8 D_15C0F4[];
extern u8 D_15BC90[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_001F8D00(Battle1F8D00Object2* self)
{
    func_004E0FC0(self);
    self->unk00 = (s32)D_178A90;
    self->unk60 = 0;
    self->unk61 = 0;
    self->unk63 = 0;
    self->unk66 = 0;
    self->unk68 = 0;
    self->unk69 = 0;
    self->unk6a = 0x10;
    self->unk6c = 1;
    self->unk80 = 0;
    self->unk88 = 0;
    self->unk8c = 0;
    self->unk0f = 2;
    self->unk90 = (s32)D_15BC70;
    self->unk00 = (s32)D_15C080;
    self->unk90 = (s32)D_15C0F4;
    self->unk65 = 0;
    self->unk6c = 0x4028;
    self->unk6a = 0x400;
    Battle1F8D00Object* target = (Battle1F8D00Object*)operator new(0x1C, 0);

    if (target != 0)
    {
        target->unk18 = (s32)D_15BC90;
        target->unk04 = 0;
        target->unk15 = 0;
        resident_packet_allocate((ResidentPacket*)target, 0x40);
    }

    self->unk98 = target;
    FlushCache(0);
    self->unka8 = 0;
    return self;
}

struct Battle1F8E00Object
{
    s32 unk00;
    u8 unk04[0x88];
    s32 unk8c;
};

extern u8 D_178A90[];
extern u8 D_15BCE0[];
extern u8 D_15BCB0[];
extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_001F8E00(Battle1F8E00Object* self, s16 value)
{
    s32 state;

    if (self != 0)
    {
        self->unk00 = (s32)D_178A90;
        s32 value8c = self->unk8c;
        s32 state2 = g_active_layer_mask;
        state = ~value8c;
        self->unk8c = value8c & state;
        g_active_layer_mask &= state;

        if (state2 != g_active_layer_mask)
        {
            g_layer_mask_changed = 1;
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_15BCE0;

            if (self != 0)
            {
                self->unk00 = (s32)D_15BCB0;

                if (self != 0)
                {
                    self->unk00 = (s32)D_15BE60;
                    lib_object_detach_owner(self);

                    if (self != 0)
                    {
                        self->unk00 = (s32)D_15BE50;

                        if (self != 0)
                        {
                            self->unk00 = (s32)D_15BE40;
                        }
                    }
                }
            }
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

#pragma push
#pragma inline_depth(6)
FieldRestartIdleCommandsCommand::~FieldRestartIdleCommandsCommand()
{
}
#pragma pop

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F8F80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F9740);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001F9DE0);

struct Battle1FA0A0Object
{
    u8 unk00[0xF00];
    u8 unkf00;
};

s32 func_001FA0A0(BattleEnemyActor* self, void* object)
{
    Battle1FA0A0Object* target = (Battle1FA0A0Object*)((s32)object + (s32)self);
    return target->unkf00 ^ (self->unkf10 & 0x3D);
}

struct Battle1FA0C0Object
{
    u8 unk00[0xEF8];
    s32 unkef8[3];
    s32 unkf04;
};

s32 func_001FA0C0(Battle1FA0C0Object* self, s32 value)
{
    return self->unkef8[value] ^ (self->unkf04 ^ 0x4CC45916);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001FA0F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001FA150);

class Battle1FA940Object;

struct Battle1FA940Object2
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
    u8 unkd4[0x198];
    Battle1FA940Object* unk26c;
};

class Battle1FA940Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

extern u8 D_15C110[];
extern u8 D_15C18C[];
extern u8 D_15C470[];
extern u8 D_15C4EC[];

void func_001FEE00(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_001FA940(Battle1FA940Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15C110;
        self->unkd0 = (s32)D_15C18C;
        Battle1FA940Object* target = self->unk26c;

        if (target != 0)
        {
            target->func_slot10();
            self->unk26c = 0;
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_15C470;
            self->unkd0 = (s32)D_15C4EC;
            func_001FEE00(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001FA9F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001FAC70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001FB9F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001FBBC0);

struct Battle1FBCC0Object
{
    s32 unk00;
    u8 unk04[0x61];
    s8 unk65;
    u8 unk66[0x6];
    s16 unk6c;
    u8 unk6e[0x4A];
    s32 unkb8;
    u8 unkbc[0x14];
    s32 unkd0;
    u8 unkd4[0xC];
    s8 unke0;
    s8 unke1;
    s8 unke2;
    s8 unke3;
    u8 unke4[0x30];
    s8 unk114;
};

void func_001FEF40(void* object0);

extern u8 D_15BCA0[];

extern u8 D_15C470[];
extern u8 D_15C4EC[];
extern u8 D_15C1A0[];
extern u8 D_15C21C[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_001FBCC0(Battle1FBCC0Object* self)
{
    func_001FEF40(self);
    self->unkd0 = (s32)D_15BCA0;
    self->unk00 = (s32)D_15C470;
    self->unkd0 = (s32)D_15C4EC;
    self->unk65 = 1;
    self->unk00 = (s32)D_15C1A0;
    self->unkd0 = (s32)D_15C21C;
    self->unk6c = 0x4017;
    self->unke0 = 0;
    self->unke1 = 0;
    self->unke2 = 0;
    self->unke3 = 0;
    self->unkb8 = 0;
    self->unk114 = 0;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001ED3E0", func_001FBD50);

