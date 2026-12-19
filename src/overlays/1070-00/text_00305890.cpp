#include "include_asm.h"
#include "overlays/1070-00/text_00305890.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/memory_card.h"
#include "overlays/1067-00/save_data.h"

void func_137F40(void* object, s32 start, s32 size);

void func_4781A0(void* object);

extern void* D_001B64BC;
extern u8 D_178930[];

struct FieldStatus140
{
    u8 unk00[0x140];
    u8 unk140;
};

struct FieldStatusRoot64BC
{
    u8 unk00[0x20];
    FieldStatus140* unk20;
};

struct FieldUpdateObject14
{
    u8 unk00[0x14];
    u32 unk14;
    u8 unk18[0x30];
    s32 unk48;
    u8 unk4c[0x24];
    u8 unk70;
};

struct FieldSharedUpdateState514
{
    u8 unk00[0x514];
    u32 unk514;
    u32 unk518;
};

extern FieldSharedUpdateState514* D_001B65B4;

/** Partial receiver containing the object passed to func_137F40 at offset 0x180. */
struct FieldHelperObjectAt180
{
    u8 unk00[0x180];
    void* object;
};

struct FieldSharedStatus149
{
    u8 unk00[0x45];
    u8 unk45;
    u8 unk46[0x103];
    u8 unk149;
};

struct FieldSharedStatus261
{
    u8 unk00[0x45];
    u8 unk45;
    u8 unk46[0x103];
    u8 unk149;
    u8 unk14a[0x117];
    u8 unk261;
};

struct FieldHalfword1050
{
    u8 unk00[0x1050];
    u16 unk1050;
};

struct FieldByte121E
{
    u8 unk00[0x121e];
    u8 unk121e;
};

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00305890);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_003059F0);

void func_00305A50(FieldFloatState20* object, float first, float second)
{
    object->unk20 = first;
    object->unk24 = second;
    object->unk28 = 40.0f;
    object->unk2c = 0.0f;
    object->unk44 = 1;
    object->unk124 = 52.0f + first;
    object->unk128 = second;
    object->unk148 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00305A90);

void func_00305B70(FieldSharedStatus149* object, u32 unused, u8 value)
{
    object->unk45 = value;
    object->unk149 = value;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00305B80);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00305C10);

s32 func_00305C20(void* object)
{
    return 4;
}

void func_00305C30(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00305C40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00305D40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_003068E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00306970);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00306B00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00307780);

/** Receiver fields initialized by func_003077E0. */
struct FieldInitializedState3C077E0
{
    void* vtable;
    u8 unk04[0x38];
    u8 state;
};

/**
 * @brief Initialize the receiver's vtable and state after its helper.
 * @param object Receiver to initialize.
 * @return The initialized receiver.
 */
void* func_003077E0(void* object)
{
    FieldInitializedState3C077E0* state = (FieldInitializedState3C077E0*)object;
    func_4781A0(object);
    state->vtable = D_178930;
    state->state = 15;
    return object;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00307820);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_003078D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00307960);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00308000);

s32 func_003081C0(void* receiver, u32 value)
{
    FieldUpdateObject14* object = (FieldUpdateObject14*)receiver;
    object->unk14 = value;
    FieldSharedUpdateState514* state = D_001B65B4;
    state->unk514 = object->unk14;
    state->unk518 = 1;
    object->unk48 = -1;
    object->unk70 = 0;
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_003081F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00308280);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00308310);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_003084E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00308820);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00308940);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_003089E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00308D80);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00308D90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00308E90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_003090B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_003093B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_003094B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00309670);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00309700);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00309BA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00309BB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00309BC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00309BD0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00309C60);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00309E40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00309ED0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00309F40);

void func_0030A0B0(FieldSharedStatus261* object, u32 unused, u8 value)
{
    object->unk45 = value;
    object->unk149 = value;
    object->unk261 = value;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030A0C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030A170);

s32 func_0030A180(void* object)
{
    return 4;
}

u8 func_0030A190(const FieldTwoSlotState* object)
{
    return object->unk66;
}

s16 func_0030A1A0(const FieldTwoSlotState* object, s32 index)
{
    return object->unk5e[index];
}

void func_0030A1B0(FieldTwoSlotState* object, s16 index)
{
    object->unk64 = index;
    object->unk5e[object->unk64] = -1;
    object->unk5c[object->unk64] = 0;
    object->unk7c = 0;
    object->unk80 = 0;
    object->unk66 = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", get_ready_slots__20BootBattleTrophyCardFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030A250);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030A340);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030A450);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030A970);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030ABC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030AD80);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030AE10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030AEA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030AFA0);

void func_0030B080(void* object)
{
    FieldHelperObjectAt180* state = (FieldHelperObjectAt180*)object;
    func_137F40(state->object, 0, 0x80);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030B0B0);

u16 func_0030BAC0(const FieldHalfword1050* object)
{
    return object->unk1050;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030BAD0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030BC20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030BD80);

u8 func_0030BE80(const FieldByte121E* object)
{
    return object->unk121e;
}

void* func_0030BE90(const FieldHalfwordByteState105A* object, s16 index)
{
    s32 count = object->unk1050;

    if (index < 0 || count < index)
    {
        return 0;
    }

    return func_003100B0(&object->unk104c, index)->value;
}

void func_0030BEF0(FieldHalfwordByteState105A* object, void* value)
{
    func_0030FED0(&object->unk104c, value);
}

void func_0030BF10(FieldHalfwordByteState105A* object, s16 value, u8 state)
{
    object->unk105e = value;
    object->unk1060 = state;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030BF20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030BF80);

void* func_0030C120(void* object)
{
    return (u8*)object + 0xFF8;
}

void func_0030C130(FieldHalfwordByteState105A* object, s16 value)
{
    if (value > 50)
    {
        object->unk105a = 50;
    }

    object->unk105a = value;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030C150);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030C1C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030C430);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030C6A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030C830);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030CE50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030CFD0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030D590);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030DC00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030DD60);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030E0A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030E5F0);

/**
 * @brief Set up a one-segment write of the save header under the object's save name.
 * @param object Field object to save.
 * @return Always 1.
 */
u8 func_0030E8C0(FieldSaveData* object)
{
    object->files[0].name = object->save_name;
    object->files[0].data = &object->save_header;
    object->files[0].size = sizeof(object->save_header);
    object->files[0].offset = 0;
    object->request.directory = object->save_name;
    object->request.file_count = 1;
    object->request.unk08 = 0;
    object->request.files = object->files;
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030E900);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030EC00);

/**
 * @brief Reset the list cursor and find the largest value at 0x3C among the list entries.
 */
void FieldSaveData::find_largest_save_count()
{
    unk105c = -1;
    written_save_number = 0;
    this->save_count = 0;
    s32 count = headers.count;

    if (count)
    {
        for (s32 index = 0; index < count; index++)
        {
            FieldClass15B9C0Entry* entry = *(FieldClass15B9C0Entry**)counted_list_node_at(&headers, index);

            if (entry && entry->save_count > save_count)
            {
                save_count = entry->save_count;
            }
        }
    }
}

/**
 * @brief Store a name, with an optional suffix, in the object's 64-byte name buffer.
 * @param object Object owning the buffer.
 * @param name Name to copy; ignored when null or too long.
 * @param suffix Text appended after the name, or null.
 */
void func_0030F180(FieldSaveData* object, const char* name, const char* suffix)
{
    field_save_set_name(object, name, suffix);
}

void func_0030F200(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030F210);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030F520);

u8 func_0030F690(void)
{
    return ((FieldStatusRoot64BC*)D_001B64BC)->unk20->unk140;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030F6A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", __dt__13FieldSaveDataFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030F930);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", __dt__14LibTrophyFlagsFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030FD40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030FDB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030FE50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_0030FED0);

/**
 * @brief Unlink and delete the node at an index.
 * @param index Zero-based node index.
 * @return One when the node existed, otherwise zero.
 */
s32 FieldCountedList::remove_save_header_node(s32 index)
{
    FieldListNode* previous = head;
    FieldListNode* node = previous->next;

    if (node == 0)
    {
        return 0;
    }

    for (s32 i = 0; i < index; i++)
    {
        if (node->next == 0)
        {
            return 0;
        }

        previous = node;
        node = node->next;
    }

    previous->next = node->next;
    delete node;
    count--;
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00310030);

FieldIndexedListNode* func_003100B0(const FieldIndexedList* list, s32 index)
{
    FieldIndexedListNode* node = list->head->next;

    for (s32 i = 0; i < index; i++)
    {
        if (node == 0)
        {
            return 0;
        }

        node = node->next;
    }

    return node;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_003100F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00310160);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00310170);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00310200);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00310550);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_003105C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00310630);

s32 func_003106C0(void* object)
{
    return 9;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_003106D0);

void func_003108C0(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_003108D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", release__14FieldImageQuadFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_003109B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", __dt__14FieldImageQuadFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00311180);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00311390);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_003115A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00311CF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00312190);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_003130A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00313B90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00314010);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_00314C00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_003154C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00305890", func_003156E0);
