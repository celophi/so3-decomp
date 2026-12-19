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
s32 func_004339F0();

s32 func_433880(void*, s32);

/** @brief Have the quad controller put a footprint under every flagged actor on the ground. */
void FieldFootprintController::update()
{
    if (!quads)
    {
        return;
    }

    FieldListLinks* head = (FieldListLinks*)g_field_context_ref->context->object_manager;
    FieldListLinks* current = head;

    while (true)
    {
        current = current->next;

        if (head == current)
        {
            break;
        }

        FieldActor* object = static_cast<FieldActor*>(current);

        // TODO: the game tests (!unk78) & 8, which is never set; I think it meant !(unk78 & 8).
        if (!object->type_flags & FIELD_TYPE_CHARACTER)
        {
            continue;
        }

        if (!(object->tint_flags & 1))
        {
            continue;
        }

        if (object->has_actor_flags(ACTOR_FLAG_FLYING))
        {
            continue;
        }

        quads->add_footprint(object, 0.0f);
    }
}

/** @brief Destroy the object. */
FieldFootprintController::~FieldFootprintController()
{
}

/** @brief Create the timed quad controller and add it to the context's object list. */
FieldFootprintController::FieldFootprintController()
{
    quads = new FieldTimedQuadController;
    g_field_context_ref->context->controllers->append_node(quads, -1);
}

/** @brief Clear the field context's pointer to this object, then destroy it. */
FieldBattleResourcePreloader::~FieldBattleResourcePreloader()
{
    ResidentContext* context = g_field_context_ref->context;

    if (this == context->battle_preloader)
    {
        context->battle_preloader = 0;
    }
}

/**
 * @brief Forget the finished reads of the preloader's requests that have no buffer any more.
 * @param object Battle preloader.
 */
void forget_unbuffered_reads(FieldEntryOwner293F0* object)
{
    s32 index;

    for (index = 0; index < BATTLE_PRELOAD_REQUEST_COUNT; index++)
    {
        if (object->entries[index].unk04 == 0)
        {
            object->entries[index].unk1c_0 = 0;
        }
    }
}

/**
 * @brief Free the buffer of the last request record, other than the current one, that can release it.
 * @return 1 when a record was freed and reset, otherwise 0.
 */
s32 FieldResourcePreloader::free_last_request_buffer()
{
    for (s32 i = 25; i > 0; i--)
    {
        if (i == current_request)
        {
            continue;
        }

        if (!requests[i].release_buffer())
        {
            continue;
        }

        requests[i].reset_request();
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
    u32 options = g_field_context_ref->context->battle_options;
    bits |= (options & 0x2) != 0;
    bits |= (options & 0x4) ? 0x2 : 0;
    bits |= (options & 0x8) ? 0x4 : 0;
    bits |= (options & 0x10) ? 0x10 : 0;
    bits |= (options & 0x20) ? 0x8 : 0;
    return bits;
}

/**
 * @brief Mark the current read complete and advance to the next pending request.
 *
 * Waits for callback_ready and any field resource block to clear. A pending cancellation clears the request's
 * completion flag. A pending refresh reconciles the records against the new selection before advancing.
 */
void FieldBattleResourcePreloader::advance_requests()
{
    if (!callback_ready)
    {
        return;
    }

    if (request_state == FIELD_REQUEST_READING)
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
            source.func_003F4EB0(battle_id, battle_formation, battle_level, flags);
            reconcile_requests(&source);
            resource_plan.func_003F5AC0();
            resource_plan.func_003F4EB0(battle_id, battle_formation, battle_level, flags);
        }

        for (; current_request < request_count; current_request++)
        {
            FieldPreloadRequest* next = &requests[current_request];

            if (!next->is_loaded && !next->read_complete && next->file_key != -1)
            {
                break;
            }
        }

        if (current_request >= request_count)
        {
            request_state = FIELD_REQUEST_COMPLETE;
        }
        else
        {
            request_state = FIELD_REQUEST_IDLE;
        }
    }

    callback_ready = 0;
}

/**
 * @brief Reconcile request records with the supplied resource plan.
 * @param source Plan whose file keys replace the current selection.
 */
void FieldBattleResourcePreloader::reconcile_requests(LibClass3F5B80* source)
{
    for (s32 i = 0; i < BATTLE_PRELOAD_REQUEST_COUNT; i++)
    {
        FieldPreloadRequest* record = &requests[i];

        if (i == 0)
        {
            record->file_key = FIELD_BATTLE_RESOURCE_MAIN;
            record->byte_capacity = (sum_aligned_resource_sizes() + 0x7FF) & ~0x7FF;
            record->slot_index = i;
            record->kind = 3;
            record->is_unaligned = 1;
            record->cancel_pending = 0;
            continue;
        }

        if (i == 2 && !include_optional_resource)
        {
            record->release();
            record->is_loaded = 1;
            continue;
        }

        if (source->func_003F4B50(i) == -1)
        {
            record->release();
            record->is_loaded = 1;
            // The original reads the member's entry here too and ignores it.
            resource_plan.func_003F4B50(i);
            continue;
        }

        record->is_loaded = 0;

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
            record->is_unaligned = 1;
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
    source.func_003F4EB0(battle_id, battle_formation, battle_level, flags);
    request_count = request_capacity = BATTLE_PRELOAD_REQUEST_COUNT;

    if (request_state == FIELD_REQUEST_READING)
    {
        refresh_pending = 1;
        callback_ready = 1;

        for (s32 i = 1; i < BATTLE_PRELOAD_REQUEST_COUNT; i++)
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
        resource_plan.func_003F4EB0(battle_id, battle_formation, battle_level, flags);

        for (; current_request < request_count; current_request++)
        {
            FieldPreloadRequest* next = &requests[current_request];

            if (!next->is_loaded && !next->read_complete && next->file_key != -1)
            {
                break;
            }
        }

        if (current_request >= request_count)
        {
            request_state = FIELD_REQUEST_COMPLETE;
        }
        else
        {
            request_state = FIELD_REQUEST_IDLE;
        }
    }
}

/**
 * @brief Select the battle to preload and rebuild the requests for it.
 * @param id Battle id.
 * @param level Battle level.
 * @param formation Enemy formation.
 * @param mode Battle mode, or -1 for none.
 * @param include_optional Whether to load the optional resource in slot 2.
 */
void FieldBattleResourcePreloader::set_resource_selection(s32 id, s32 level, u8 formation, s8 mode, bool include_optional)
{
    battle_id = id;
    battle_level = level;
    battle_formation = formation;
    include_optional_resource = include_optional;
    battle_mode = mode;
    rebuild_requests();
}

/**
 * @brief Start pending battle reads when the field state and available memory permit.
 * @param flag One to request cancellation, zero to continue loading.
 */
void FieldBattleResourcePreloader::update_requests(s32 flag)
{
    ResidentContext* context = g_field_context_ref->context;
    ResidentContextStateFlags* flags = &context->state_flags;

    if (flags->battle_starting && current_request > 0)
    {
        if (request_state == FIELD_REQUEST_IDLE)
        {
            if (!field_records_blocked())
            {
                request_state = FIELD_REQUEST_COMPLETE;
            }
        }
        else
        {
            FieldResourcePreloader::update_requests(flag);
        }

        return;
    }

    if (flags->menu_open)
    {
        if (request_state == FIELD_REQUEST_RECLAIMING || request_state == FIELD_REQUEST_REMOVING)
        {
            FieldResourcePreloader::update_requests(flag);
            return;
        }

        if (request_state == FIELD_REQUEST_READING)
        {
            flag = 1;
        }
        else
        {
            return;
        }
    }

    if (request_state == FIELD_REQUEST_IDLE && flag == 0)
    {
        if (callback_ready)
        {
            return;
        }

        if (!(context->sounds->music_delay <= 0.0f))
        {
            return;
        }

        if (field_records_blocked())
        {
            return;
        }

        if (resident_sound_bank_set_get_pending(g_field_context_ref->context->sound_banks))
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
            FieldListLinks* link = reinterpret_cast<FieldListLinks*>(&owner->sentinel);
            bool busy = false;

            for (;;)
            {
                link = link->next;

                if (reinterpret_cast<FieldListLinks*>(&owner->sentinel) == link)
                {
                    break;
                }

                FieldResourceLoadTask* item = static_cast<FieldResourceLoadTask*>(link);

                if (item->get_load_kind() == FIELD_LOAD_KIND_CONTEXT && this != item && item->poll_request_release() == 2)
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

            if (!next->is_loaded && !next->read_complete && next->file_key != -1)
            {
                break;
            }
        }

        bool finished;

        if (current_request >= request_count)
        {
            request_state = FIELD_REQUEST_COMPLETE;
            finished = true;
        }
        else
        {
            request_state = FIELD_REQUEST_IDLE;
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
            record->borrows_buffer = 0;
        }

        start_current_read();
        return;
    }

    if (request_state == FIELD_REQUEST_READING && flag == 1)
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
        request_state = FIELD_REQUEST_CANCELLED;
        return;
    }

    FieldResourcePreloader::update_requests(flag);
}
