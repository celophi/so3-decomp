#include "include_asm.h"
#include "overlays/1067-00/text_00200710.h"
#include "main/resident_data.h"
#include "overlays/lib/clip_region.h"
#include "main/decode_stream.h"
#include "overlays/1067-00/text_0028E530.h"

typedef unsigned __int128 FieldLocalQword;

extern "C" s32 func_0022A160(void*);



extern "C" void func_001FF5A0(void*, u32, u32);

extern "C" void func_001FF7F0(FieldFlaggedPointerA0*, u32);

union FieldLocalVector4
{
    u32 words[4];
    FieldLocalQword packed;
};


extern "C" bool func_00227280(FieldState3BA*);

extern "C" float g_frame_ticks;

struct FieldSlot { u8 pad[0x20]; FieldLocalQword unk20; };
struct FieldState704 { u8 pad[0x704]; u32 unk704; };
struct FieldState79C { u8 pad[0x79C]; u8 unk79c; };
struct FieldState794 { u8 pad[0x794]; u8 unk794; };
struct FieldState570 { u8 pad[0x570]; u8 unk570; };
struct FieldNested634 { u8 pad[0x634]; u32 unk634; };
struct FieldOuter870 { u8 pad[0x838]; FieldNested634* unk838; u8 pad83c[0x34]; void* unk870; };
struct FieldFlagTarget { u8 pad[0x6A]; u16 flags; };
struct FieldItem10 {
    FieldFlagTarget* target;
    u8 pad04[8];
    u8 unk0_1 : 2;
    u8 unk2 : 1;
    u8 unk3_7 : 5;
    u8 pad0d[3];
};
struct FieldListAC { u8 pad[0xA4]; FieldItem10* items; s32 count; };
struct FieldStateAD { u8 pad[0xA0]; void* unka0; u8 pad_a4[9]; u8 unkad_0 : 1; u8 unkad_rest : 7; };
struct FieldState820 { u8 pad[0x820]; void* unk820; };
struct FieldState634 { u8 pad[0x5A0]; u8 unk5a0; u8 pad5a1[0x93]; void* unk634; };
struct FieldState2C { u8 pad[0x1C]; u32 unk1c; u32 unk20; float unk24; u8 pad28[4]; u8 unk2c_0 : 1; u8 unk2c_rest : 7; };

extern "C" int func_00206280(void*);

extern "C" void func_4C9010(FieldOuter870*, void*, void*);

extern "C" void func_4A5E60(FieldState820*, void*, void*);

extern "C" void func_4D5C90(void*);

extern "C" void func_448250(FieldState634*);

struct FieldState544 { u8 pad[0x544]; float source; };
struct FieldMotion {
    FieldState544* source;
    u8 pad04[0x6C];
    u32 flags;
    u8 pad74[0x6C];
    float start;
    float target;
    float duration;
    float step;
};
struct FieldMotion2 {
    u8 pad00[0x70]; u32 flags;
    u8 pad74[0x84]; float current;
    u8 padFC[0xC]; float fallback;
    u8 pad10C[0x14]; float duration;
    float change;
    float target;
};
struct FieldMotion3 {
    u8 pad00[0x70]; u32 flags;
    float duration;
    float change;
    float target;
    u8 pad80[0x74]; float current;
    u8 padF8[0xC]; float fallback;
};
struct FieldMotion4 {
    u8 pad00[0x70]; u32 flags;
    u8 pad74[0x3C]; float current;
    float previous;
    u8 padB8[4]; float duration;
    float change;
    float target;
};

struct FieldCallbackBase { u8 pad[0xC]; };
class FieldCallbackObject : FieldCallbackBase
{
public:
    virtual void action(s32);

    virtual void finish();
};

extern "C" void func_00205260(FieldCallbackState*);

extern "C" void func_00204E40(FieldCallbackState*);

extern "C" void* func_00204A10(void*);

extern "C" void func_45B0E0(void*, void*, bool);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00200710", func_00200710);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00200710", func_002007B0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00200710", func_00200970);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00200710", func_00200B30);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00200710", func_00200CC0);

/**
 * @brief Report this object's default list kind.
 * @return Always 1.
 */
s32 FieldClass150DC0::get_default_list_kind()
{
    return 1;
}

/**
 * @brief Return the fixed script state value.
 * @return One.
 */
s32 FieldClass150DC0::func_00201520()
{
    return 1;
}

/**
 * @brief Read the field frame increment.
 * @return Current frame increment.
 */
float FieldClass150DC0::func_00201530()
{
    return g_frame_ticks;
}

/** @brief Queue the script object for release. */
void FieldClass150DC0::func_001DD7B0()
{
    resident_enqueue_object(g_resident_release_queues, this);
}

extern "C" void func_00201560(void* object)
{
    lib_object_detach_owner(object);
    resident_enqueue_object(g_resident_release_queues, object);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00200710", func_00201590);

/** Partial stream loader with vtable D_150DF0 in main data, decoded a part per update. */
struct FieldStreamLoader150DF0
{
    u8 unk00[0x24];
    ResidentDecodeStream stream;
    u8 unk40[9];
    u8 unk49_0 : 1;
    u8 started : 1;
    u8 ready : 1;
    u8 decoded : 1;
    u8 unk49_4_7 : 4;
};

/**
 * @brief Decode the next part of the stream once it is started and ready, until it is decoded.
 * @param loader Loader to update.
 */
extern "C" void func_00201660(FieldStreamLoader150DF0* loader)
{
    if (loader->started && loader->ready && !loader->decoded)
    {
        if (resident_continue_stream_decode(g_resident_resource_decoder, &loader->stream, func_002910D0(g_field_context_ref)))
        {
            loader->decoded = 1;
        }
    }
}

void func_002016F0(FieldResourceList14* object, s32 first, s32 second)
{
    FieldResourceListNode* node = &object->unk14;

    for (;;)
    {
        node = node->next;

        if (&object->unk14 == node)
        {
            break;
        }

        FieldResourceListEntry* entry = (FieldResourceListEntry*)node;
        u8 enabled = entry->unk49_1;

        if (enabled && (enabled ? entry->unk49_3 : 1) &&
            (((entry->unk1c == 0x43484152 || entry->unk1c == 0x41545243) &&
              first == (u16)entry->unk20) ||
             (entry->unk1c == 0x414E494D && second == (u16)entry->unk20)))
        {
            entry->unk40--;
        }
    }
}

void func_002017B0(FieldResourceList14* object, s32 first, s32 second)
{
    FieldResourceListNode* node = &object->unk14;

    for (;;)
    {
        node = node->next;

        if (&object->unk14 == node)
        {
            break;
        }

        FieldResourceListEntry* entry = (FieldResourceListEntry*)node;
        u8 enabled = entry->unk49_1;

        if (enabled && (enabled ? entry->unk49_3 : 1) &&
            (((entry->unk1c == 0x43484152 || entry->unk1c == 0x41545243) &&
              first == (u16)entry->unk20) ||
             (entry->unk1c == 0x414E494D && second == (u16)entry->unk20)))
        {
            entry->unk40++;
        }
    }
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00200710", func_00201870);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00200710", func_002019C0);

/** List object keyed by the word at 0x44. */
class FieldKeyedListObject : public FieldListObject
{
public:
    u8 unk14[0x30];
    s32 key;
};

/**
 * @brief Destroy every listed object whose key matches.
 * @param list Resource list to walk.
 * @param key Key of the objects to destroy.
 */
void func_00201CF0(FieldResourceList14* list, s32 key)
{
    FieldClass150060* current;
    FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&list->unk14)->unk08;

    for (;;)
    {
        current = node;

        if (!node || reinterpret_cast<FieldClass150060*>(&list->unk14) == node)
        {
            break;
        }

        node = node->unk08;

        if (key == static_cast<FieldKeyedListObject*>(current)->key)
        {
            static_cast<FieldListObject*>(current)->func_001DD7B0();
        }
    }
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00200710", func_00201D70);

u32 func_00201E20(FieldResourceList14* object, u32 kind, u32 key)
{
    FieldResourceListNode* node = &object->unk14;
    FieldResourceListNode* sentinel = node;

    for (;;)
    {
        node = node->next;

        if (!node || sentinel == node)
        {
            break;
        }

        FieldResourceListEntry* entry = (FieldResourceListEntry*)node;

        if (kind == entry->unk1c && key == entry->unk20)
        {
            return entry->unk49_1 ? entry->unk18 : entry->unk14;
        }
    }

    return 0;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00200710", func_00201EA0);

/**
 * @brief Destroy the listed objects, keeping the ones flagged to stay when asked to.
 * @param list Resource list to walk.
 * @param keep_flagged Nonzero keeps the objects with the stay flag.
 */
void func_00201FF0(FieldResourceList14* list, s32 keep_flagged)
{
    FieldClass150060* current;
    FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&list->unk14)->unk08;

    for (;;)
    {
        current = node;

        if (!node || reinterpret_cast<FieldClass150060*>(&list->unk14) == node)
        {
            break;
        }

        node = node->unk08;

        if (reinterpret_cast<FieldStreamLoader150DF0*>(current)->unk49_0 && keep_flagged)
        {
            continue;
        }

        static_cast<FieldListObject*>(current)->func_001DD7B0();
    }
}

/** @brief Update the inherited node list while both context gates are clear. */
void FieldClass150E10::update()
{
    ResidentContext* context = g_field_context_ref->context;

    if (!context->unk08)
    {
        return;
    }

    if (context->unkde_1 || (context->unk08->unk60 & 1))
    {
        return;
    }

    LibUpdateList& list = *this;
    list.update_nodes();
}

void FieldClass150E10::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Report this object's default list kind.
 * @return Always 12.
 */
s32 FieldClass150E10::get_default_list_kind()
{
    return 12;
}

/** @brief Release every node still in the list. */
FieldClass150E10::~FieldClass150E10()
{
    FieldClass150060* current;
    FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&sentinel)->unk08;

    for (;;)
    {
        current = node;

        if (!node || reinterpret_cast<FieldClass150060*>(&sentinel) == node)
        {
            break;
        }

        node = node->unk08;
        static_cast<FieldListObject*>(current)->func_001DD7B0();
    }
}
