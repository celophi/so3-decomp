#include "include_asm.h"
#include "overlays/1067-00/text_00200710.h"
#include "main/resident_data.h"
#include "overlays/lib/clip_region.h"
#include "main/decode_stream.h"
#include "overlays/1067-00/text_0028E530.h"
#include "overlays/1067-00/text_001ED7E0.h"
#include "overlays/1067-00/text_0021DB80.h"
#include "overlays/1067-00/text_0026EE10.h"
#include "overlays/1067-00/text_00272360.h"
#include "overlays/1067-00/text_002764D0.h"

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

/**
 * @brief Release the retained resource's buffers, clear its object lists and detach it from the context.
 * @param resource Retained field resource.
 */
extern "C" void func_00200710(FieldClass150DB0* resource)
{
    delete resource->unk8a0;
    resource->unk8a0 = 0;
    resource->list4.func_001DD730();
    resource->list0.func_001DD730();
    resource->list1.func_001DD730();
    resource->list2.func_001DD730();
    resource->list3.func_001DD730();
    resource->list5.func_001DD730();
    delete resource->unk8b0;
    g_field_context_ref->context->unk5c = 0;
}

/**
 * @brief Hand the retained resource's object lists back to the field: each node is detached and appended to the
 * context list it came from.
 * @param resource Retained field resource.
 */
extern "C" void func_002007B0(FieldClass150DB0* resource)
{
    {
        FieldClass1502A0* destination = reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58);
        FieldClass150060* current;
        FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&resource->list0.sentinel)->unk08;

        for (;;)
        {
            current = node;

            if (reinterpret_cast<FieldClass150060*>(&resource->list0.sentinel) == node)
            {
                break;
            }

            node = node->unk08;
            lib_object_detach_owner(current);
            destination->append_node(current, -1);
        }
    }

    {
        FieldClass1502A0* destination = g_field_context_ref->context->unk4c;
        FieldClass150060* current;
        FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&resource->list1.sentinel)->unk08;

        for (;;)
        {
            current = node;

            if (reinterpret_cast<FieldClass150060*>(&resource->list1.sentinel) == node)
            {
                break;
            }

            node = node->unk08;
            lib_object_detach_owner(current);
            destination->append_node(current, -1);
        }
    }

    {
        FieldClass154E90* objects = static_cast<FieldClass154E90*>(g_field_context_ref->context->unk54);
        FieldClass150060* current;
        FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&resource->list2.sentinel)->unk08;

        for (;;)
        {
            current = node;

            if (reinterpret_cast<FieldClass150060*>(&resource->list2.sentinel) == node)
            {
                break;
            }

            node = node->unk08;
            lib_object_detach_owner(current);
            objects->append_node(current, -1);
        }
    }

    {
        FieldClass1505F0* shapes = static_cast<FieldClass1505F0*>(g_field_context_ref->context->unk3c);
        FieldClass150060* current;
        FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&resource->list3.sentinel)->unk08;

        for (;;)
        {
            current = node;

            if (reinterpret_cast<FieldClass150060*>(&resource->list3.sentinel) == node)
            {
                break;
            }

            node = node->unk08;
            lib_object_detach_owner(current);
            shapes->append_node(current, -1);
        }
    }

    {
        FieldClass1522C0* loaders = static_cast<FieldClass1522C0*>(g_field_context_ref->context->unk34);
        FieldClass150060* current;
        FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&resource->list5.sentinel)->unk08;

        for (;;)
        {
            current = node;

            if (reinterpret_cast<FieldClass150060*>(&resource->list5.sentinel) == node)
            {
                break;
            }

            node = node->unk08;
            lib_object_detach_owner(current);
            loaders->append_node(current, -1);
        }
    }
}

/**
 * @brief Take the field's objects into the retained resource: each node of the context lists is detached and
 * appended to the resource's matching list.
 * @param resource Retained field resource.
 */
extern "C" void func_00200970(FieldClass150DB0* resource)
{
    {
        FieldClass1502A0* source = reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58);
        FieldClass150060* current;
        FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&source->sentinel)->unk08;

        for (;;)
        {
            current = node;

            if (reinterpret_cast<FieldClass150060*>(&source->sentinel) == node)
            {
                break;
            }

            node = node->unk08;
            lib_object_detach_owner(current);
            resource->list0.append_node(current, -1);
        }
    }

    {
        FieldClass1502A0* source = g_field_context_ref->context->unk4c;
        FieldClass150060* current;
        FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&source->sentinel)->unk08;

        for (;;)
        {
            current = node;

            if (reinterpret_cast<FieldClass150060*>(&source->sentinel) == node)
            {
                break;
            }

            node = node->unk08;
            lib_object_detach_owner(current);
            resource->list1.append_node(current, -1);
        }
    }

    {
        FieldClass154E90* objects = static_cast<FieldClass154E90*>(g_field_context_ref->context->unk54);
        FieldClass150060* current;
        FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&objects->FieldClass1502A0::sentinel)->unk08;

        for (;;)
        {
            current = node;

            if (reinterpret_cast<FieldClass150060*>(&objects->FieldClass1502A0::sentinel) == node)
            {
                break;
            }

            node = node->unk08;
            lib_object_detach_owner(current);
            resource->list2.append_node(current, -1);
        }
    }

    {
        FieldClass1505F0* shapes = static_cast<FieldClass1505F0*>(g_field_context_ref->context->unk3c);
        FieldClass150060* current;
        FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&shapes->sentinel)->unk08;

        for (;;)
        {
            current = node;

            if (reinterpret_cast<FieldClass150060*>(&shapes->sentinel) == node)
            {
                break;
            }

            node = node->unk08;
            lib_object_detach_owner(current);
            resource->list3.append_node(current, -1);
        }
    }

    {
        FieldClass1522C0* loaders = static_cast<FieldClass1522C0*>(g_field_context_ref->context->unk34);
        FieldClass150060* current;
        FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&loaders->FieldClass1502A0::sentinel)->unk08;

        for (;;)
        {
            current = node;

            if (reinterpret_cast<FieldClass150060*>(&loaders->FieldClass1502A0::sentinel) == node)
            {
                break;
            }

            node = node->unk08;
            lib_object_detach_owner(current);
            resource->list5.append_node(current, -1);
        }
    }
}

/** @brief Clear the first two object lists, then destroy the lists and the script context. */
FieldClass150DB0::~FieldClass150DB0()
{
    list0.func_001DD730();
    list1.func_001DD730();
}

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

/** Stream loader with vtable D_150DF0 in main data, decoded a part per update. */
class FieldClass150DF0 : public FieldListObject
{
public:
    /** @brief Release the loaded allocation unless it was handed over, and free the part buffer. */
    virtual ~FieldClass150DF0();

    /** @brief Detach the loader and queue it for release. */
    virtual void func_001DD7B0();

    /** @brief Decode the next part of the stream once it is started and ready, until it is decoded. */
    virtual void update();

    void* allocation;
    u8* buffer;
    u8 unk1c[8];
    ResidentDecodeStream stream;
    u8 unk40[9];
    u8 unk49_0 : 1;
    u8 started : 1;
    u8 ready : 1;
    u8 decoded : 1;
    u8 handed_over : 1;
    u8 unk49_5_7 : 3;
};

/** @brief Detach the loader and queue it for release. */
void FieldClass150DF0::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Release the loaded allocation unless it was handed over, and free the part buffer. */
FieldClass150DF0::~FieldClass150DF0()
{
    if (allocation && !handed_over)
    {
        resident_queue_allocation_release(g_resident_release_queues, allocation);
    }

    if (buffer)
    {
        delete[] buffer;
    }
}

/** @brief Decode the next part of the stream once it is started and ready, until it is decoded. */
void FieldClass150DF0::update()
{
    if (started && ready && !decoded)
    {
        if (resident_continue_stream_decode(g_resident_resource_decoder, &stream, func_002910D0(g_field_context_ref)))
        {
            decoded = 1;
        }
    }
}

void func_002016F0(FieldResourceList14* object, s32 first, u32 second)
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

/**
 * @brief Drop a reference from each loaded character and animation entry with a key, freeing the data of entries
 * that reach zero.
 * @param object Resource list.
 * @param character_key Key of the CHAR and CTRA entries.
 * @param animation_key Key of the ANIM entries.
 */
void func_00201870(FieldResourceList14* object, s32 character_key, u32 animation_key)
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
              character_key == (u16)entry->unk20) ||
             (entry->unk1c == 0x414E494D && animation_key == (u16)entry->unk20)))
        {
            entry->unk40--;

            if (entry->unk40 <= 0)
            {
                entry->unk49_2 = 0;
                entry->unk49_3 = 0;

                if (entry->unk14)
                {
                    resident_queue_allocation_release(g_resident_release_queues, (void*)entry->unk14);
                    entry->unk14 = 0;
                }
            }
        }
    }
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00200710", func_002019C0);

/** List object keyed by the word at 0x44. */
class FieldKeyedListObject : public FieldListObject
{
public:
    u8 unk14[8];
    u32 unk1c;
    u32 unk20;
    u8 unk24[0x20];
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

/**
 * @brief Destroy every listed object whose two words and key all match.
 * @param object Resource list to walk.
 * @param first Word to match at 0x1C.
 * @param second Word to match at 0x20.
 * @param key Key to match.
 */
void func_00201D70(FieldResourceList14* object, u32 first, u32 second, u32 key)
{
    FieldClass150060* current;
    FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&object->unk14)->unk08;

    for (;;)
    {
        current = node;

        if (!node || reinterpret_cast<FieldClass150060*>(&object->unk14) == node)
        {
            break;
        }

        node = node->unk08;
        FieldKeyedListObject* entry = static_cast<FieldKeyedListObject*>(current);

        if (first == entry->unk1c && second == entry->unk20 && key == entry->key)
        {
            static_cast<FieldListObject*>(current)->func_001DD7B0();
        }
    }
}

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

/**
 * @brief Decode a packed resource entry into a new buffer from the default heap.
 * @param entry Entry whose packed data to decode.
 * @return The new buffer, or null when the entry has no data or no buffer could be allocated.
 */
static inline u8* field_decode_resource(FieldResourceListEntry* entry)
{
    ResidentResourceHeader* source = (ResidentResourceHeader*)entry->unk18;

    if (!source)
    {
        return 0;
    }

    void* heap = resident_exchange_allocation_heap(0);
    u8* buffer = resident_allocate_decode_buffer(g_resident_resource_decoder, source, 0, 1);
    resident_exchange_allocation_heap(heap);

    if (!buffer)
    {
        return 0;
    }

    resident_decode_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)entry->unk18,
                                   (void*)(((u32)buffer + 0x7F) & ~0x7F), 0);
    return buffer;
}

/**
 * @brief Find the data of a resource entry, decoding a packed CTRA entry into a new buffer.
 * @param object Resource list to search.
 * @param kind Resource kind to match.
 * @param key Resource key to match.
 * @param result Byte receiving 1 when the data was decoded into a new buffer and 0 otherwise, or null.
 * @return The entry's data, the new buffer, or null when no matching entry exists or decoding fails.
 */
void* func_00201EA0(FieldResourceList14* object, u32 kind, u32 key, s8* result)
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

        if (kind != entry->unk1c || key != entry->unk20)
        {
            continue;
        }

        if (kind == 0x41545243 && entry->unk49_1)
        {
            if (result)
            {
                *result = 1;
            }

            return field_decode_resource(entry);
        }

        if (result)
        {
            *result = 0;
        }

        return (void*)((entry->unk14 + 0x7F) & ~0x7F);
    }

    return 0;
}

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

        if (reinterpret_cast<FieldClass150DF0*>(current)->unk49_0 && keep_flagged)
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
