#include "include_asm.h"
#include "overlays/1067-00/text_002764D0.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/1067-00/text_002CABC0.h"
#include "main/resident_data.h"
#include "overlays/lib/battle_setup.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "main/sound_set.h"
#include "main/sound.h"
#include "overlays/1067-00/text_002F3310.h"
#include "overlays/1067-00/text_002D3BD0.h"
#include "overlays/1067-00/text_002AE9E0.h"
#include "overlays/1067-00/text_002F9C90.h"
#include "overlays/lib/renderer.h"
#include "ee.h"
#include "overlays/lib/character.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "main/utility.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/1067-00/text_00207AF0.h"


/** Resource blob header; the blob's byte size is its second word. */
struct FieldResourceBlob155560
{
    u32 unk00;
    u32 size;
};

/** FieldClass154D20 with vtable D_155560 in main data that owns an aligned copy of its resource blob. */
class FieldClass155560 : public FieldClass154D20
{
public:
    FieldClass155560()
    {
        unk14 = 0;
    }

    /** @brief Free the resource copy, then destroy the inherited storage. */
    virtual ~FieldClass155560();

    /** @brief Do nothing. */
    virtual void func_0020BDA0();

    /**
     * @brief Copy another channel's resource blob into new aligned storage and bind it.
     * @param other Source channel.
     */
    virtual void func_0020BD00(FieldClass154D20* other);

    u8* unk10;
    u8* unk14;
};

typedef struct FieldFlagState271B0
{
    u8 unk00[0x14];
    float unk14;
    u8 unk18[0x410];
    s32 unk428;
    u8 unk42c[0x171];
    u8 unk59d_0 : 1;
    u8 unk59d_1 : 1;
    u8 unk59d_2_7 : 6;
} FieldFlagState271B0;

/** Script state holding the active party's character ids. */
typedef struct FieldPartyState276F0
{
    u8 unk00[0x424];
    s32 count;
    s32 ids[3];
} FieldPartyState276F0;

typedef struct FieldFlagState2B320
{
    u8 unk00[0x24];
    s32 unk24;
    u8 unk28[0x24];
    u8 unk4c_0 : 1;
    u8 unk4c_1 : 1;
    u8 unk4c_2 : 1;
    u8 unk4c_3 : 1;
    u8 unk4c_4 : 1;
    u8 unk4c_5 : 1;
    u8 unk4c_6_7 : 2;
    u8 unk4d[0x1C];
    u8 unk69_0 : 1;
    u8 unk69_1 : 1;
    u8 unk69_2_7 : 6;
} FieldFlagState2B320;

typedef struct FieldEntry293F0
{
    u8 unk00[4];
    u32 unk04;
    u8 unk08[0x14];
    u8 unk1c_0 : 1;
    u8 unk1c_1_7 : 7;
    u8 unk1d[3];
} FieldEntry293F0;

typedef struct FieldEntryOwner293F0
{
    u8 unk00[0x1C];
    FieldEntry293F0* entries;
} FieldEntryOwner293F0;

typedef struct FieldLookupNode2BF70
{
    u8 unk00[8];
    struct FieldLookupNode2BF70* next;
    u8 unk0c[8];
    u32 unk14;
} FieldLookupNode2BF70;

typedef struct FieldLookupList2BF70
{
    u8 unk00[0x14];
    FieldLookupNode2BF70 head;
} FieldLookupList2BF70;

typedef struct FieldFlagEntry2BB00
{
    u8 unk00_0 : 1;
    u8 unk00_1 : 1;
    u8 unk00_2 : 1;
    u8 unk00_3_7 : 5;
    u8 unk01[0x1F];
} FieldFlagEntry2BB00;

typedef struct FieldFlagTable2BB00
{
    u8 unk00[0xCC];
    FieldFlagEntry2BB00 entries[8];
} FieldFlagTable2BB00;

typedef struct FieldFloatState28F00
{
    u8 unk00[0x340];
    float unk340;
    float unk344;
    float unk348;
    float unk34c;
} FieldFloatState28F00;

typedef struct FieldState2BAF0
{
    u8 unk00[0x1CC];
    u32 unk1cc;
    u8 unk1d0[0x18];
    u8 unk1e8;
} FieldState2BAF0;

typedef struct FieldQword27A9A0
{
    unsigned __int128 value;
} FieldQword27A9A0;

typedef struct FieldState27B2A0
{
    u8 unk00[0x14];
    u32 unk14;
    u32 unk18;
    u8 unk1c[0x0C];
    u32 unk28;
    u32 unk2c;
    u32 unk30;
    u32 unk34;
} FieldState27B2A0;

typedef struct FieldSource2A550
{
    u8 unk00[0x70];
    u32 unk70;
} FieldSource2A550;

typedef struct FieldState2A550
{
    u8 unk00[0x14];
    u32 unk14;
    u32 unk18;
    u8 unk1c[0x0C];
    u32 unk28;
    u32 unk2c;
    u32 unk30;
    u8 unk34[0x1C];
    u32 unk50;
    u32 unk54;
    u8 unk58[0x10];
    u8 unk68;
    u8 unk69_0 : 1;
    u8 unk69_1_7 : 7;
} FieldState2A550;

typedef struct FieldState27A9A0
{
    u8 unk00[0x14];
    u32 unk14;
    u32 unk18;
    u8 unk1c[0x0C];
    u32 unk28;
    u32 unk2c;
    u32 unk30;
    u8 unk34[0x24C];
    FieldQword27A9A0 unk280;
    FieldQword27A9A0 unk290;
} FieldState27A9A0;


/* US Field uses shortened names for these resident copy and fill routines. */
extern "C" s32 func_4339F0();

extern "C" s32 func_433880(void*, s32);

extern "C" void* memcpy_guess(void* destination, const void* source, u32 size);

extern "C" void* memset_guess(void* destination, s32 value, u32 size);


INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_002764D0);

s32 func_00276BE0(FieldFlagState271B0* object)
{
    object->unk428 = g_field_context_ref->context->unkdc;
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_00276C00);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_00276CE0);

s32 func_00276DF0(void* object)
{
    g_field_context_ref->context->unk44->unk52_0 = 1;
    return 1;
}

/**
 * @brief Create a FieldClass15BBB0 in the renderer's list and reset the script's scale.
 * @param object Script state.
 * @return Always 1.
 */
s32 func_00276E20(FieldFlagState271B0* object)
{
    static_cast<LibRenderer*>(g_renderer)->append_node(new (0) FieldClass15BBB0, -1);
    object->unk14 = 1.0f;
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_00276E90);

/**
 * @brief Create a FieldClass15BA30 and add it to the update list.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 func_00277110(void* object)
{
    g_update_list->append_node(new (0) FieldClass15BA30, -1);
    return 1;
}

/**
 * @brief Create a FieldClass15BA10 and add it to the update list.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 func_00277160(void* object)
{
    g_update_list->append_node(new (0) FieldClass15BA10, -1);
    return 1;
}

s32 func_002771B0(FieldFlagState271B0* object)
{
    object->unk59d_1 = object->unk428 != 0;
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_002771E0);

s32 func_00277320(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_00277330);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_00277500);

/**
 * @brief Create a FieldClass15B1D0 and add it to the update list.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 func_002775C0(void* object)
{
    g_update_list->append_node(new (0) FieldClass15B1D0, -1);
    return 1;
}

s32 func_00277610(FieldFlagState271B0* object)
{
    g_fixed_frame_step = (object->unk428 & 1) != 0;
    return 1;
}

s32 func_00277630(void* object)
{
    return 1;
}

s32 func_00277640(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_00277650);

/**
 * @brief Collect the ids of the party's present characters.
 * @param object Script state receiving the ids and their count.
 * @return Always 1.
 */
s32 func_002776F0(FieldPartyState276F0* object)
{
    LibCharacterRecord* records = (LibCharacterRecord*)resident_find_entry(resident_get_entry_table(resident_get_system()), 2);
    s32 count;

    object->ids[0] = -1;
    object->ids[1] = -1;
    object->ids[2] = -1;
    count = 0;

    for (s32 i = 0; i < 3; i++)
    {
        if (records[i].stat_limit_type == 0 && records[i].character_id != 0)
        {
            object->ids[count] = records[i].character_id;
            count++;
        }
    }

    object->count = count;
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_00277790);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_002779C0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_00277A40);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_00277B40);


s32 func_00277CA0(void* object)
{
    return 1;
}

/**
 * @brief Create a FieldClass155610 and add it to the context's object list.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 func_00277CB0(void* object)
{
    g_field_context_ref->context->unk4c->append_node(new FieldClass155610, -1);
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_00277D10);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_00277F30);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_00278250);

/** @brief Detach the controller and add it to the resident release queue. */
void FieldClass1553B0::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

void func_002782D0(void* object)
{
    lib_object_detach_owner(object);
    resident_enqueue_object(g_resident_release_queues, object);
}

s32 func_00278300(FieldObject155540* object)
{
    return 4;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_00278310);

FieldClass155540::~FieldClass155540()
{
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_00278760);

/** @brief Free the resource copy, then destroy the inherited storage. */
FieldClass155560::~FieldClass155560()
{
    if (unk14)
    {
        ::operator delete(unk14);
        unk14 = 0;
    }
}

/** @brief Do nothing. */
void FieldClass155560::func_0020BDA0()
{
}

/**
 * @brief Copy another channel's resource blob into new aligned storage and bind it.
 * @param other Source channel.
 */
void FieldClass155560::func_0020BD00(FieldClass154D20* other)
{
    u8* data = static_cast<FieldClass155560*>(other)->unk10;

    unk10 = data;

    FieldResourceBlob155560* blob = reinterpret_cast<FieldResourceBlob155560*>(((u32)data + 0x7F) & ~0x7F);

    unk14 = static_cast<u8*>(memalign(0x80, blob->size));

    if (unk14)
    {
        memcpy_guess(reinterpret_cast<void*>(((u32)unk14 + 0x7F) & ~0x7F), blob, blob->size);
        func_0045B210(this, reinterpret_cast<void*>(((u32)unk14 + 0x7F) & ~0x7F));
    }
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_002789F0);

FieldClass155580::~FieldClass155580()
{
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_00278AE0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_00278B70);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_00278C00);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_00278CF0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_00278D90);

/**
 * @brief Copy the vector at 0x50 to the target object's vector at 0x220.
 * @param arg Unused.
 */
void FieldClass155580::func_00204EC0(void* arg)
{
    unk310->unk220 = unk50;
}

void func_00278F00(FieldFloatState28F00* object, float target, float duration)
{
    if (duration == 0.0f)
    {
        object->unk340 = target;
    }
    else
    {
        object->unk34c = target;
        object->unk348 = duration;
        object->unk344 = (target - object->unk340) / duration;
    }
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_00278F40);

/** @brief Copy the value at 0x340 into the target's vector at 0x220, then run the base handler. */
void FieldClass155580::func_001DE3B0()
{
    if (unk310)
    {
        unk310->unk220.w = unk340;
    }

    FieldClass1535B0::func_001DE3B0();
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_00279050);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", update__16FieldClass155610Fv);

/** @brief Destroy the object. */
FieldClass155610::~FieldClass155610()
{
}

/** @brief Create the timed quad controller and add it to the context's object list. */
FieldClass155610::FieldClass155610()
{
    unk20 = new FieldTimedQuadController;
    g_field_context_ref->context->unk4c->append_node(unk20, -1);
}

FieldBattleResourcePreloader::~FieldBattleResourcePreloader()
{
    ResidentContext* context = g_field_context_ref->context;

    if (this == context->unk1c)
    {
        context->unk1c = 0;
    }
}

void func_002793F0(FieldEntryOwner293F0* object)
{
    s32 index;

    for (index = 0; index < 26; index++)
    {
        if (object->entries[index].unk04 == 0)
        {
            object->entries[index].unk1c_0 = 0;
        }
    }
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_00279440);

/**
 * @brief Build the LibClass3F5B80 option bits from the field context's word at offset 0xD0.
 * @return Bits 0, 1, 2, 4 and 3 for context bits 1, 2, 3, 4 and 5.
 */
static inline u8 settings_option_flags()
{
    u32 bits = 0;
    u32 options = g_field_context_ref->context->unkd0;
    bits |= (options & 0x2) != 0;
    bits |= (options & 0x4) ? 0x2 : 0;
    bits |= (options & 0x8) ? 0x4 : 0;
    bits |= (options & 0x10) ? 0x10 : 0;
    bits |= (options & 0x20) ? 0x8 : 0;
    return bits;
}

void FieldBattleResourcePreloader::advance_requests()
{
    if (!callback_ready)
    {
        return;
    }

    if (request_state == 1)
    {
        if (field_records_blocked())
        {
            return;
        }

        FieldPreloadRequest* record = &requests[current_request];

        if (!record->cancel_pending)
        {
            record->read_complete = 1;
        }
        else
        {
            record->read_complete = 0;
            record->cancel_pending = 0;
        }

        if (refresh_pending)
        {
            refresh_pending = 0;
            u8 flags = settings_option_flags();
            LibClass3F5B80 source;
            source.func_003F4EB0(unk7c8, unk7d4, unk7cc, flags);
            reconcile_requests(&source);
            resource_plan.func_003F5AC0();
            resource_plan.func_003F4EB0(unk7c8, unk7d4, unk7cc, flags);
        }

        for (; current_request < request_count; current_request++)
        {
            FieldPreloadRequest* next = &requests[current_request];

            if (!next->unk16_0 && !next->read_complete && next->file_key != -1)
            {
                break;
            }
        }

        if (current_request >= request_count)
        {
            request_state = 5;
        }
        else
        {
            request_state = 0;
        }
    }

    callback_ready = 0;
}

void FieldBattleResourcePreloader::reconcile_requests(LibClass3F5B80* source)
{
    for (s32 i = 0; i < 0x1A; i++)
    {
        FieldPreloadRequest* record = &requests[i];

        if (i == 0)
        {
            record->file_key = 0xD7E;
            record->byte_capacity = (func_002CBAE0() + 0x7FF) & ~0x7FF;
            record->slot_index = i;
            record->kind = 3;
            record->unk16_2 = 1;
            record->cancel_pending = 0;
            continue;
        }

        if (i == 2 && !include_optional_resource)
        {
            record->release();
            record->unk16_0 = 1;
            continue;
        }

        if (source->func_003F4B50(i) == -1)
        {
            record->release();
            record->unk16_0 = 1;
            // The original reads the member's entry here too and ignores it.
            resource_plan.func_003F4B50(i);
            continue;
        }

        record->unk16_0 = 0;

        if (resource_plan.func_003F4B50(i) != source->func_003F4B50(i))
        {
            record->release();
            s32 size = -1;

            if (i == 2)
            {
                size = 0x9C000;
            }

            s32 value = source->func_003F4B50(i);
            record = &requests[i];
            record->file_key = value;

            if (size <= 0)
            {
                record->byte_capacity = (resident_get_resource_size(g_resource_archive, record->file_key) + 0x7FF) & ~0x7FF;
            }
            else
            {
                record->byte_capacity = (size + 0x7FF) & ~0x7FF;
            }

            record->slot_index = i;
            record->kind = 3;
            record->unk16_2 = 1;
            record->read_complete = 0;
        }
    }

    current_request = 0;
}

/** @brief Rebuild the resource records from the current settings and reconcile pending reads. */
void FieldBattleResourcePreloader::rebuild_requests()
{
    start_delay = 0x1E;
    LibClass3F5B80 source;
    u8 flags = settings_option_flags();
    source.func_003F4EB0(unk7c8, unk7d4, unk7cc, flags);
    request_count = request_capacity = 0x1A;

    if (request_state == 1)
    {
        refresh_pending = 1;
        callback_ready = 1;

        for (s32 i = 1; i < 0x1A; i++)
        {
            FieldPreloadRequest* record = &requests[i];

            if (resource_plan.func_003F4B50(i) != source.func_003F4B50(i))
            {
                u32 byte_count = record->byte_capacity;
                u32 buffer_address = record->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);
                record->read_complete = 0;
                record->cancel_pending = 1;
            }
            else
            {
                u32 byte_count = record->byte_capacity;
                u32 buffer_address = record->buffer_address();
                record->request_address = resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);

                if (record->request_address)
                {
                    callback_ready = 0;
                }
            }
        }
    }
    else
    {
        reconcile_requests(&source);
        resource_plan.func_003F5AC0();
        resource_plan.func_003F4EB0(unk7c8, unk7d4, unk7cc, flags);

        for (; current_request < request_count; current_request++)
        {
            FieldPreloadRequest* next = &requests[current_request];

            if (!next->unk16_0 && !next->read_complete && next->file_key != -1)
            {
                break;
            }
        }

        if (current_request >= request_count)
        {
            request_state = 5;
        }
        else
        {
            request_state = 0;
        }
    }
}

void FieldBattleResourcePreloader::set_resource_selection(s32 id, s32 area, u8 kind, s8 mode, bool flag)
{
    unk7c8 = id;
    unk7cc = area;
    unk7d4 = kind;
    include_optional_resource = flag;
    unk7d5 = mode;
    rebuild_requests();
}

void FieldBattleResourcePreloader::update_requests(s32 flag)
{
    ResidentContext* context = g_field_context_ref->context;
    ResidentContextFlagsDD* flags = &context->unkdd;

    if (flags->unk4 && current_request > 0)
    {
        if (request_state == 0)
        {
            if (!field_records_blocked())
            {
                request_state = 5;
            }
        }
        else
        {
            FieldResourcePreloader::update_requests(flag);
        }

        return;
    }

    if (flags->unk6)
    {
        if (request_state == 10 || request_state == 7)
        {
            FieldResourcePreloader::update_requests(flag);
            return;
        }

        if (request_state == 1)
        {
            flag = 1;
        }
        else
        {
            return;
        }
    }

    if (request_state == 0 && flag == 0)
    {
        if (callback_ready)
        {
            return;
        }

        if (!(context->unk58->unk1e0 <= 0.0f))
        {
            return;
        }

        if (field_records_blocked())
        {
            return;
        }

        if (resident_sound_bank_set_get_pending(g_field_context_ref->context->unk24))
        {
            return;
        }

        if (current_request == 0)
        {
            if (start_delay > 0)
            {
                start_delay--;
                return;
            }

            FieldResourceLoaderList* owner = static_cast<FieldResourceLoaderList*>(this->owner);
            FieldClass150060* link = reinterpret_cast<FieldClass150060*>(&owner->sentinel);
            bool busy = false;

            for (;;)
            {
                link = link->unk08;

                if (reinterpret_cast<FieldClass150060*>(&owner->sentinel) == link)
                {
                    break;
                }

                FieldResourceLoadTask* item = static_cast<FieldResourceLoadTask*>(link);

                if (item->get_load_kind() == 1 && this != item && item->poll_request_release() == 2)
                {
                    busy = true;
                }
            }

            if (busy)
            {
                return;
            }
        }

        if (func_4339F0() < 0x177000)
        {
            return;
        }

        for (; current_request < request_count; current_request++)
        {
            FieldPreloadRequest* next = &requests[current_request];

            if (!next->unk16_0 && !next->read_complete && next->file_key != -1)
            {
                break;
            }
        }

        bool finished;

        if (current_request >= request_count)
        {
            request_state = 5;
            finished = true;
        }
        else
        {
            request_state = 0;
            finished = false;
        }

        if (finished)
        {
            return;
        }

        FieldPreloadRequest* record = &requests[current_request];
        record->release_buffer();

        if (!record->buffer_address())
        {
            u32 byte_count = record->byte_capacity;
            FlushCache(0);
            s32 buffer_address = func_433880((void*)byte_count, 0x40);

            if (!buffer_address)
            {
                return;
            }

            record->buffer_base = buffer_address;
            record->unk08_0 = 0;
        }

        start_current_read();
        return;
    }

    if (request_state == 1 && flag == 1)
    {
        for (s32 i = 0; i < request_count; i++)
        {
            FieldPreloadRequest* record = &requests[i];
            u32 byte_count = record->byte_capacity;
            u32 buffer_address = record->buffer_address();
            resident_cancel_resource_requests(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);
            record->read_complete = 0;
            record->cancel_pending = 1;
        }

        current_request = 0;
        request_state = 9;
        return;
    }

    FieldResourcePreloader::update_requests(flag);
}

void func_0027A3E0(FieldFlagState2B320* object)
{
    object->unk4c_3 = 0;
    object->unk24 = -3;
    object->unk69_1 = 0;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_0027A420);

void func_0027A550(FieldState2A550* object, u32 value14, const FieldSource2A550* source,
                   const void* data, u32 value18, u32 value28, u32 value2c, u32 value30)
{
    object->unk14 = value14;
    object->unk54 = source->unk70;
    object->unk18 = value18;
    object->unk28 = value28;
    object->unk2c = value2c;
    object->unk30 = value30;

    if (data != 0)
    {
        memcpy_guess(object->unk58, data, 0x10);
    }
    else
    {
        memset_guess(object->unk58, 0, 0x10);
    }

    object->unk68 = 0;
    object->unk69_0 = 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_0027A5E0);

void func_0027A6B0(FieldFlagState2B320* object)
{
    object->unk4c_3 = 0;
    object->unk24 = -3;
    object->unk69_1 = 0;
}

void func_0027A6F0(FieldState2A550* object, u32 value14, u32 value50,
                   const void* data, u32 value18, u32 value28, u32 value2c, u32 value30)
{
    object->unk14 = value14;
    object->unk18 = value18;
    object->unk28 = value28;
    object->unk2c = value2c;
    object->unk30 = value30;

    if (data != 0)
    {
        memcpy_guess(object->unk58, data, 0x10);
    }
    else
    {
        memset_guess(object->unk58, 0, 0x10);
    }

    object->unk68 = 0;
    object->unk50 = value50;
    object->unk69_0 = 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_0027A780);

void func_0027A9A0(FieldState27A9A0* object, u32 value14,
                   const FieldQword27A9A0* first, const FieldQword27A9A0* second,
                   u32 value18, u32 value28, u32 value2c, u32 value30)
{
    object->unk28 = value28;
    object->unk2c = value2c;
    object->unk30 = value30;
    object->unk14 = value14;
    object->unk18 = value18;
    object->unk280 = *first;
    object->unk290 = *second;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_0027A9D0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_0027AA60);

/** @brief Release the attached handle and update the state flag selected by bit 5. */
void func_0027ABF0(FieldObject22E680* object)
{
    if (object->unk50 != 0)
    {
        resident_sound_iclear_target(g_sound, reinterpret_cast<ResidentSoundEmitter*>(object->unk50));
        object->unk50 = 0;
    }

    if (object->unk4c_5 == 0)
    {
        object->unk4c_0 = 1;
    }
    else
    {
        object->unk4c_3 = 1;
    }
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_0027AC70);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_0027AFC0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_0027B140);

void func_0027B2A0(FieldState27B2A0* object, u32 value14, u32 value18,
                   u32 value28, u32 value34, u32 value2c, u32 value30)
{
    object->unk14 = value14;
    object->unk18 = value18;
    object->unk28 = value28;
    object->unk34 = value34;
    object->unk2c = value2c;
    object->unk30 = value30;
}

/** Owner of a FieldClass155780 list whose sentinel starts at offset 0x14. */
struct FieldSoundList27B2C0
{
    u8 unk00[0x14];
    FieldClass150060 head;
};

/**
 * @brief Run slot 0x24 on every listed object.
 * @param object Owner of the list.
 */
extern "C" void func_0027B2C0(ResidentContextObject58* object)
{
    FieldSoundList27B2C0* list = reinterpret_cast<FieldSoundList27B2C0*>(object);
    FieldClass150060* node = &list->head;

    for (;;)
    {
        node = node->unk08;

        if (&list->head == node)
        {
            break;
        }

        static_cast<FieldClass155780*>(node)->func_slot24();
    }
}

void func_0027B320(FieldFlagState2B320* object)
{
    object->unk4c_3 = 0;
    object->unk24 = -3;
}

/** Partial list node with a flag byte at offset 0x4C. */
struct FieldNode27B350
{
    u8 unk00[8];
    FieldNode27B350* next;
    u8 unk0c[0x40];
    u8 unk4c_0 : 1;
    u8 unk4c_1_2 : 2;
    u8 unk4c_3 : 1;
    u8 unk4c_4_7 : 4;
};

/** Partial owner of a node list whose sentinel starts at offset 0x14. */
struct FieldList27B350
{
    u8 unk00[0x14];
    FieldNode27B350 head;
};

/**
 * @brief Set bit 3 of the flag byte on every listed node.
 * @param object Owner of the list.
 */
extern "C" void func_0027B350(FieldList27B350* object)
{
    FieldNode27B350* node = &object->head;

    while (1)
    {
        node = node->next;

        if (&object->head == node)
        {
            break;
        }

        node->unk4c_3 = 1;
    }
}

void func_0027B390(ResidentContextObject58* object, u32 value, s32 force)
{
    if (value != object->unk1e4 || force != 0)
    {
        object->unk1ea_4 = 1;
        object->unk1e4 = value;
    }
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_0027B3D0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_0027B4C0);

/** Partial list node with a signed word at offset 0x24. */
struct FieldNode27B5F0
{
    u8 unk00[8];
    FieldNode27B5F0* next;
    u8 unk0c[0x18];
    s32 unk24;
};

/** Partial owner of a node list whose sentinel starts at offset 0x14. */
struct FieldList27B5F0
{
    u8 unk00[0x14];
    FieldNode27B5F0 head;
};

/**
 * @brief Test whether any listed node has a non-negative word at offset 0x24.
 * @param object Owner of the list.
 * @return One when such a node exists, otherwise zero.
 */
extern "C" s32 func_0027B5F0(const FieldList27B5F0* object)
{
    const FieldNode27B5F0* node = &object->head;

    while (1)
    {
        node = node->next;

        if (&object->head == node)
        {
            break;
        }

        s32 waiting = node->unk24 <= -1;

        if (!waiting)
        {
            return 1;
        }
    }

    return 0;
}

/** Listed object with kind flags and a key at offset 0x54 or 0x270, depending on its kind. */
struct FieldKeyedNode27B640
{
    u8 unk00[8];
    FieldKeyedNode27B640* next;
    u8 unk0c[0x10];
    u32 kind_flags;
    u8 unk20[0x2C];
    u8 unk4c_0 : 1;
    u8 unk4c_1_7 : 7;
    u8 unk4d[7];
    s32 key54;
    u8 unk58[0x218];
    s32 key270;
};

/** Partial owner of a keyed node list whose sentinel starts at offset 0x14. */
struct FieldKeyedList27B640
{
    u8 unk00[0x14];
    FieldKeyedNode27B640 head;
};

/**
 * @brief Mark every listed object whose key matches.
 * @param object Object table.
 * @param key Key to match.
 */
void func_0027B640(ResidentContextObject58* object, s32 key)
{
    FieldKeyedList27B640* list = reinterpret_cast<FieldKeyedList27B640*>(object);
    FieldKeyedNode27B640* node = &list->head;

    for (;;)
    {
        node = node->next;

        if (&list->head == node)
        {
            break;
        }

        if (node->kind_flags & 2)
        {
            if (key == node->key54)
            {
                node->unk4c_0 = 1;
            }
        }
        else if (node->kind_flags & 8)
        {
            if (key == node->key270)
            {
                node->unk4c_0 = 1;
            }
        }
    }
}

/**
 * @brief Set bit 0 of the flag byte on every listed node.
 * @param object Owner of the list.
 */
extern "C" void func_0027B6D0(FieldList27B350* object)
{
    FieldNode27B350* node = &object->head;

    while (1)
    {
        node = node->next;

        if (&object->head == node)
        {
            break;
        }

        node->unk4c_0 = 1;
    }
}

/**
 * @brief Test the state byte of the receiver's attached object.
 * @param object Field-context object to inspect.
 * @return One when the attachment exists and its byte at +0x15 is 5.
 */
s32 func_0027B710(ResidentContextObject58* object)
{
    ResidentContextAttachment* attachment = object->unk1c8;

    if (attachment == 0)
    {
        return 0;
    }

    if (attachment->unk15 == 5)
    {
        return 1;
    }

    return 0;
}

/**
 * @brief Stop the music if it's playing, then ask the music loader to remove itself and forget it.
 * @param list List holding the loader.
 */
void func_0027B740(FieldClass1557B0* list)
{
    list->release_music_loader();
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_0027B7D0);

void func_0027BAF0(FieldState2BAF0* object, u32 value, s32 unused)
{
    object->unk1cc = value;
    object->unk1e8 = 1;
}

s32 func_0027BB00(FieldFlagTable2BB00* object, s8 index)
{
    FieldFlagEntry2BB00* entry = &object->entries[index];

    if (entry->unk00_2)
    {
        return 1;
    }

    return entry->unk00_0 ? 2 : 0;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_0027BB50);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_0027BC80);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_0027BDD0);

FieldLookupNode2BF70* func_0027BF70(FieldLookupList2BF70* object, u32 key)
{
    FieldLookupNode2BF70* node = &object->head;
    FieldLookupNode2BF70* head = node;

    while (1)
    {
        node = node->next;

        if (node == 0)
        {
            break;
        }

        if (head == node)
        {
            break;
        }

        if (key == node->unk14)
        {
            return node;
        }
    }

    return 0;
}

/**
 * @brief Run slot 0x24 on every listed object, reading each link before the call.
 * @param object Owner of the list.
 */
extern "C" void func_0027BFC0(ResidentContextObject58* object)
{
    FieldSoundList27B2C0* list = reinterpret_cast<FieldSoundList27B2C0*>(object);
    FieldClass150060* node = list->head.unk08;

    for (;;)
    {
        FieldClass150060* current = node;

        if (current == 0)
        {
            break;
        }

        if (&list->head == current)
        {
            break;
        }

        node = node->unk08;
        static_cast<FieldClass155780*>(current)->func_slot24();
    }
}

/**
 * @brief Run the shutdown hook on each object in the retained list.
 * @param object Owner of the list.
 */
void func_0027C020(ResidentContextObject58* object)
{
    FieldSoundList27B2C0* list = reinterpret_cast<FieldSoundList27B2C0*>(object);
    FieldClass150060* node = list->head.unk08;

    for (;;)
    {
        FieldClass150060* current = node;

        if (current == 0)
        {
            break;
        }

        if (&list->head == current)
        {
            break;
        }

        node = node->unk08;
        static_cast<FieldClass155780*>(current)->func_slot20();
    }
}

void func_0027C080(FieldFlagState2B320* object)
{
    if (!object->unk4c_5)
    {
        object->unk4c_0 = 1;
    }
    else
    {
        object->unk4c_3 = 1;
    }
}

/** Sound list entry with its id, sound handle and play parameters. */
struct FieldSoundNode27C0D0
{
    u8 unk00[8];
    FieldSoundNode27C0D0* next;
    u8 unk0c[8];
    s32 id;
    u8 unk18[0xC];
    s32 sound;
    u8 unk28[0x10];
    u32 first;
    u32 second;
    u32 third;
    u32 mode;
    s32 state;
    u8 unk4c_0_1 : 2;
    u8 unk4c_2 : 1;
    u8 unk4c_3_7 : 5;
};

/** Owner of a sound entry list whose sentinel starts at offset 0x14. */
struct FieldSoundEntries27C0D0
{
    u8 unk00[0x14];
    FieldSoundNode27C0D0 head;
};

/**
 * @brief Update the selected entry with four caller values.
 * @param context Resident entry collection.
 * @param id Selected entry identifier.
 * @param first First value to store.
 * @param mode Mode value to store.
 * @param second Second value to store.
 * @param third Third value to store.
 */
void func_0027C0D0(void* context, s32 id, u32 first, u32 mode, u32 second, u32 third)
{
    FieldSoundEntries27C0D0* entries = static_cast<FieldSoundEntries27C0D0*>(context);
    FieldSoundNode27C0D0* node = &entries->head;

    for (;;)
    {
        node = node->next;

        if (&entries->head == node)
        {
            break;
        }

        if (id == node->id)
        {
            node->first = first;
            node->mode = mode;
            node->second = second;
            node->third = third;
            node->unk4c_2 = 1;
            node->state = 5;
            break;
        }
    }
}

/**
 * @brief Stop the sound of the selected entry.
 * @param context Resident entry collection.
 * @param id Selected entry identifier.
 * @param extra Passed on to the sound stop.
 */
void func_0027C130(void* context, s32 id, u32 extra)
{
    FieldSoundEntries27C0D0* entries = static_cast<FieldSoundEntries27C0D0*>(context);
    FieldSoundNode27C0D0* node = &entries->head;

    for (;;)
    {
        node = node->next;

        if (&entries->head == node)
        {
            break;
        }

        if (id == node->id)
        {
            resident_sound_stop(g_sound, node->sound, extra);
            break;
        }
    }
}

/**
 * @brief Start moving the receiver's level at offset 0x1D0 toward a target.
 * @param object Field-context object holding the level.
 * @param target Level to reach.
 * @param duration Requested duration; raised to at least one, and lengthened when the rate would pass 2000.
 */
void func_0027C180(ResidentContextObject58* object, float target, float duration)
{
    float rate = target - object->unk1d0;

    rate = ee_abs(rate);

    if (duration < 1.0f)
    {
        duration = 1.0f;
    }

    rate /= duration;

    if (rate > 2000.0f)
    {
        duration *= rate / 2000.0f;
    }

    object->unk1d8 = duration;
    object->unk1dc = target;
    object->unk1d4 = (target - object->unk1d0) / duration;
}

/**
 * @brief Give the object the next order after the last listed object with the same key, then append it.
 * @param object Object to append.
 * @param kind List kind, or DEFAULT_NODE_KIND to use the node's virtual kind.
 */
void FieldClass1557B0::append_node(void* object, s32 kind)
{
    FieldOrderedNode1557B0* added = static_cast<FieldOrderedNode1557B0*>(object);
    float last = -1.0f;
    FieldOrderedNode1557B0* node = reinterpret_cast<FieldOrderedNode1557B0*>(&sentinel);

    for (;;)
    {
        node = node->next;

        if (reinterpret_cast<FieldOrderedNode1557B0*>(&sentinel) == node)
        {
            break;
        }

        if (node->key == added->key && node->unk24 <= -1 && !(node->order <= last))
        {
            last = node->order;
        }
    }

    if (last != -1.0f)
    {
        added->order = last + 1.0f;
    }

    LibUpdateList::append_node(object, kind);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", update__16FieldClass1557B0Fv);

/**
 * @brief Apply the stored context identifier using the supplied transition value.
 * @param object Field-context object containing the identifier.
 * @param value Second transition value.
 */
void func_0027CB20(ResidentContextObject58* object, s32 value)
{
    func_0027CB50(object, object->unk1bc, 0, value);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", func_0027CB50);

/** @brief Delete the listed objects, release the music loader and free the decode buffer. */
FieldClass1557B0::~FieldClass1557B0()
{
    func_001DD730();
    release_music_loader();

    if (unk1cc)
    {
        delete[] unk1cc;
        unk1cc = 0;
    }
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002764D0", __ct__16FieldClass1557B0Fv);

/** @brief Destroy the object through its base chain. */
FieldClass1556C0::~FieldClass1556C0()
{
}

// TODO: Out of line in other units but inlined here, so it is only inline in this unit.
inline FieldClass152740::~FieldClass152740()
{
}

// TODO: Inlined into FieldClass1556F0's destructor; the out-of-line copy follows it.
/** @brief Destroy the object through its base chain. */
inline FieldClass155720::~FieldClass155720()
{
}

/** @brief Destroy the object through its base chain. */
FieldClass1556F0::~FieldClass1556F0()
{
}


/**
 * @brief Report this object's default list kind.
 * @return Always 2.
 */
s32 FieldClass1557B0::get_default_list_kind()
{
    return 2;
}

/** @brief Delete this object. */
void FieldClass1557B0::func_001DD7B0()
{
    delete this;
}

