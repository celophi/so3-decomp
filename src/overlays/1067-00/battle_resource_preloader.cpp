#include "include_asm.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/menu_camera.h"
#include "sdk/main/libkernl_00121940.h"
#include "main/resident_data.h"
#include "overlays/lib/battle_setup.h"
#include "main/sound_set.h"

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

/* US Field uses shortened names for these resident copy and fill routines. */
extern "C" s32 func_004339F0();

extern "C" s32 func_433880(void*, s32);

extern "C" void func_002AFDD0(FieldTimedQuadController* controller, FieldClass152430* object, float delay);

/** @brief Hand every shown, flagged actor in the context's object list to the controller. */
void FieldClass155610::update()
{
    if (!unk20)
    {
        return;
    }

    FieldClass150060* head = (FieldClass150060*)g_field_context_ref->context->unk04;
    FieldClass150060* current = head;

    while (true)
    {
        current = current->unk08;

        if (head == current)
        {
            break;
        }

        FieldClass152430* object = static_cast<FieldClass152430*>(current);

        // TODO: the game tests (!unk78) & 8, which is never set; I think it meant !(unk78 & 8).
        if (!object->unk78 & 8)
        {
            continue;
        }

        if (!(object->unk208 & 1))
        {
            continue;
        }

        if (object->test_unk204(2))
        {
            continue;
        }

        func_002AFDD0(unk20, object, 0.0f);
    }
}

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

/**
 * @brief Free the buffer of the last request record, other than the current one, that can release it.
 * @param loader Preloader whose records are searched from record 25 down to record 1.
 * @return 1 when a record was freed and reset, otherwise 0.
 */
extern "C" s32 func_00279440(FieldResourcePreloader* loader)
{
    for (s32 i = 25; i > 0; i--)
    {
        if (i == loader->current_request)
        {
            continue;
        }

        if (!loader->requests[i].release_buffer())
        {
            continue;
        }

        loader->requests[i].reset_request();
        return 1;
    }

    return 0;
}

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

        if (func_004339F0() < 0x177000)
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
