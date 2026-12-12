#include "include_asm.h"
#include "overlays/1067-00/text_00200710.h"
#include "main/resident_data.h"
#include "overlays/lib/clip_region.h"
#include "main/decode_stream.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/text_0028E530.h"
#include "overlays/1067-00/text_001ED7E0.h"
#include "overlays/1067-00/text_0021DB80.h"
#include "overlays/1067-00/text_0026EE10.h"
#include "overlays/1067-00/text_00272360.h"
#include "overlays/1067-00/text_002764D0.h"
#include "overlays/1067-00/text_0020E4B0.h"
#include "overlays/1067-00/text_0020DA30.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "overlays/1067-00/text_0027E520.h"
#include "overlays/1067-00/text_0024DE80.h"
#include "overlays/1067-00/field_class_154C10.h"
#include "overlays/lib/renderer.h"
#include "main/system.h"
#include "main/utility.h"
#include "main/entry_table.h"
#include "main/heap.h"
#include "sdk/main/libc_guess_0013A4C0.h"

extern "C" void func_0023AD60(FieldResourceLoaderList* owner, s16 load_kind);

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

/** Marker on the player's marker list. */
struct FieldMarkerNode : public FieldClass150060
{
    u8 unk0c[0xDC];
    float unke8;
    char name[0x10];
    u8 unkfc;
    s8 unkfd;
};

/** @brief Initialize the script registers, stack depth and command flags. */
inline FieldClass150DC0::FieldClass150DC0()
{
    number = 0.0f;
    stack_depth = 0;
    instruction_index = 0;
    unk420 = 0;
    unk424 = 0;
    unk4c8_0 = 0;
    unk4c8_1 = 0;
}

/** @brief Save the field's state: script context, player markers, camera, context links and flags. */
FieldClass150DB0::FieldClass150DB0()
{
    unk8d0 = -1;
    context74 = 0;
    unk8b8 = 0;
    FieldClass1502A0* markers;
    ResidentContext08* loader = g_field_context_ref->context->unk08;
    resource_index = loader->unkb8;
    unk8ea = loader->unkf3;
    unk8eb = loader->unkf4;
    FieldClass154C10* player = reinterpret_cast<FieldClass154C10*>(loader->current_object);

    if (player)
    {
        unk8c4 = player->unk1e0;

        if (player->unkA8)
        {
            func_0020DF80(reinterpret_cast<FieldClass151640*>(player->unkA8), &list4);
        }

        unk7b0 = player->unkc0;
        unk8ee_1 = player->unk1fa_1;
        markers = &player->unkdc;

        if (markers->node_count)
        {
            unk8a0 = static_cast<FieldSavedMarker*>(resident_heap_allocate(g_field_context_ref->context->unk6c, 0x180));

            if (unk8a0)
            {
                memset_guess(unk8a0, 0, 0x180);
                s32 i = 0;
                FieldSavedMarker* saved = unk8a0;
                FieldMarkerNode* node = reinterpret_cast<FieldMarkerNode*>(markers);

                for (;;)
                {
                    node = static_cast<FieldMarkerNode*>(node->unk08);

                    if (reinterpret_cast<FieldMarkerNode*>(markers) == node)
                    {
                        break;
                    }

                    memcpy_guess(saved->name, node->name, 0x10);
                    saved->unk14 = 0;
                    i++;
                    saved->unk00 = node->unke8;
                    saved->unk15 = node->unkfd;
                    saved++;

                    if (i >= 0x10)
                    {
                        break;
                    }
                }
            }
        }
        else
        {
            unk8a0 = 0;
        }
    }

    context14 = g_field_context_ref->context->unk14;
    FieldClass151460* motion = &static_cast<FieldClass152410*>(context14)->unk30;
    FieldClass151460* view = &static_cast<FieldClass152410*>(context14)->unk250;

    if (motion)
    {
        unk7d0 = motion->unk10;
    }

    if (view)
    {
        unk7e0 = view->unk10;
    }

    memcpy_guess(camera_name, static_cast<FieldClass152410*>(context14)->camera_name, 0x11);
    unk8e9 = static_cast<FieldClass152410*>(context14)->unk36e;

    if (motion)
    {
        unk800 = motion->unk50;
    }

    if (view)
    {
        unk810 = view->unk50;
    }

    FieldClass1516A0* field = reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38);
    script = *field;
    script.owner = 0;
    ResidentContextObject52* receiver_source = g_field_context_ref->context->unk44;
    receiver.unk00 = receiver_source->unk34;
    receiver.unk04 = receiver_source->unk38;
    receiver.unk08 = receiver_source->unk3c;
    receiver.unk0c = receiver_source->unk40;
    context3c = static_cast<FieldClass1505F0*>(g_field_context_ref->context->unk3c);
    context04 = static_cast<FieldClass14FE30*>(g_field_context_ref->context->unk04);
    context6c = static_cast<ResidentHeap*>(g_field_context_ref->context->unk6c);
    context34 = static_cast<FieldClass1522C0*>(g_field_context_ref->context->unk34);
    context4c = g_field_context_ref->context->unk4c;
    context54 = static_cast<FieldClass154E90*>(g_field_context_ref->context->unk54);
    context58 = g_field_context_ref->context->unk58;
    context64 = g_field_context_ref->context->unk64;
    context24 = g_field_context_ref->context->unk24;
    context28 = g_field_context_ref->context->unk28;
    context68 = reinterpret_cast<FieldClass159010*>(g_field_context_ref->context->unk68);
    FieldClass153730* batch = g_field_context_ref->context->unk08->unke0;
    unk8c0 = -1;

    if (batch)
    {
        unk8c0 = batch->unk1210;
    }

    unk8ed_1 = g_field_context_ref->context->unkde_5;
    unk8ed_2 = g_field_context_ref->context->unkdf_1;
    unk8d4 = g_field_context_ref->context->unkb0.unk00;
    unk8bc = g_field_context_ref->context->unkd4;
    object_slots = g_field_context_ref->context->object_slots;
    unk8ed_0 = g_fixed_frame_step;
    unk8ed_6 = loader->unkf5_4;
    unk8ed_7 = static_cast<FieldClass156B50*>(g_field_context_ref->context->unk20)->unk34_2;
    unk8ee_0 = g_field_context_ref->context->unkde_3;
    unk8b0 = g_field_context_ref->context->unk5c;
    g_field_context_ref->context->unk5c = 0;
    FieldClass152F00* character = static_cast<FieldClass152F00*>(g_field_context_ref->context->unk18);
    unk7f0 = character->unk20;
    memcpy_guess(unk830, character->unk4a8, 0x40);
    unk7c0 = field->unk5e0;
    unk820 = field->unk5f0;
    unk870 = field->unk600;
    unk8d6 = g_field_context_ref->context->unkaa;
    unk8ed_3 = g_field_context_ref->context->unkdd.unk4;
    unk8ed_4 = g_field_context_ref->context->unkdd.unk6;
    unk8ed_5 = g_field_context_ref->context->unkde_4;
    unk8ee_3 = static_cast<LibRenderer*>(g_renderer)->unk4468->unkaf;
    unk8ee_2 = static_cast<LibRenderer*>(g_renderer)->unk4464->unkaf;
    unk8ec = field->unk59c;
    resident_store_entry(resident_get_entry_table(resident_get_system()), this, 5);
}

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

/**
 * @brief Decode a packed resource entry into a new buffer from the default heap and mark it loaded and decoded.
 * @param entry Entry to load.
 * @return False when no buffer could be allocated, otherwise true (also when the entry has no data).
 */
static inline bool field_load_resource(FieldResourceListEntry* entry)
{
    ResidentResourceHeader* source = (ResidentResourceHeader*)entry->unk18;

    if (!source)
    {
        return true;
    }

    void* heap = resident_exchange_allocation_heap(0);
    u8* buffer = resident_allocate_decode_buffer(g_resident_resource_decoder, source, 0, 1);
    resident_exchange_allocation_heap(heap);
    entry->unk14 = (u32)buffer;

    if (!entry->unk14)
    {
        return false;
    }

    resident_decode_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)entry->unk18,
                                   (void*)((entry->unk14 + 0x7F) & ~0x7F), 0);
    entry->unk49_2 = 1;
    entry->unk49_3 = 1;
    return true;
}

/**
 * @brief Allocate a buffer for a packed resource entry and start decoding it as a stream, marking it loaded.
 *
 * When no buffer can be allocated the context's loader list gets load kinds 1 and 2.
 * @param entry Entry to load.
 * @return False when no buffer could be allocated or the stream did not start, otherwise true (also when the entry
 *         has no data).
 */
static inline bool field_start_resource(FieldResourceListEntry* entry)
{
    if (!entry->unk18)
    {
        return true;
    }

    func_00433AA0();
    ResidentResourceHeader* source = (ResidentResourceHeader*)entry->unk18;
    void* heap = resident_exchange_allocation_heap(0);
    u8* buffer = resident_allocate_decode_buffer(g_resident_resource_decoder, source, 0, 1);
    resident_exchange_allocation_heap(heap);
    entry->unk14 = (u32)buffer;

    if (!entry->unk14)
    {
        FieldResourceLoaderList* owner = (FieldResourceLoaderList*)g_field_context_ref->context->unk30;
        func_0023AD60(owner, 1);
        func_0023AD60(owner, 2);
        return false;
    }

    if (!resident_start_stream_decode(g_resident_resource_decoder, (ResidentDecodeStream*)entry->unk24,
                                      (ResidentResourceHeader*)entry->unk18, (u8*)((entry->unk14 + 0x7F) & ~0x7F), 0))
    {
        return false;
    }

    entry->unk49_2 = 1;
    entry->unk49_3 = 0;
    return true;
}

/**
 * @brief Load the selected character and animation resources.
 * @param object Resource list to process.
 * @param character_key Key of character resources to process.
 * @param animation_key Key of animation resources to process.
 * @param mode Select synchronous loading when nonzero.
 * @return One when loading succeeds and the resident state permits it, otherwise zero.
 */
u8 func_002019C0(FieldResourceList14* object, s32 character_key, s32 animation_key, u8 mode)
{
    FieldResourceListNode* node = &object->unk14;
    bool result = true;

    while (result)
    {
        node = node->next;

        if (&object->unk14 == node)
        {
            break;
        }

        FieldResourceListEntry* entry = (FieldResourceListEntry*)node;
        u8 enabled = entry->unk49_1;

        if (enabled && !(enabled ? entry->unk49_3 : 1) &&
            ((entry->unk1c == 0x43484152 && character_key == (u16)entry->unk20) ||
             (entry->unk1c == 0x414E494D && animation_key == (u16)entry->unk20)))
        {
            if (!mode)
            {
                result = false;
            }

            if (!entry->unk49_2)
            {
                if (mode)
                {
                    if (!field_load_resource(entry))
                    {
                        result = false;
                    }
                }
                else if (!field_start_resource(entry))
                {
                    result = false;
                }
            }
        }
    }

    ResidentContext08* loader = g_field_context_ref->context->unk08;

    if (!loader)
    {
        result = false;
    }
    else if (!loader->unkf5_5)
    {
        result = false;
    }

    return result;
}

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
