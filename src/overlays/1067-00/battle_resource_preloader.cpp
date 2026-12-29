#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/field_sounds.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "sdk/main/libkernl_00121940.h"
#include "main/resident_data.h"
#include "main/sound_set.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/transitions.h"

enum
{
    REBUILD_DELAY_UPDATES = 30,
    MUSIC_BUFFER_SIZE = 0x9C000,
    READ_FREE_MEMORY = 0x177000,
    BATTLE_RECORD_KIND = 3
};

/** @brief Clear the field context's pointer to this object, then destroy it. */
FieldBattleResourcePreloader::~FieldBattleResourcePreloader()
{
    ResidentContext* context = g_field_context_ref->context;

    if (this == context->battle_preloader)
    {
        context->battle_preloader = 0;
    }
}

/** @brief Forget the finished reads of the requests that have no buffer any more. */
void FieldBattleResourcePreloader::forget_unbuffered_reads()
{
    s32 index;

    for (index = 0; index < BATTLE_PRELOAD_REQUEST_COUNT; index++)
    {
        if (requests[index].buffer_base == 0)
        {
            requests[index].read_complete = 0;
        }
    }
}

/**
 * @brief Free the last buffer that isn't being read into, to make room.
 * @return One when a buffer was freed, otherwise zero.
 */
s32 FieldResourcePreloader::free_last_request_buffer()
{
    for (s32 i = BATTLE_PRELOAD_REQUEST_COUNT - 1; i > 0; i--)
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
 * @brief Convert the script's outfit options for LibBattleSetup::prepare.
 * @return LibBattleSetup::OutfitFlag bits.
 */
static inline u8 outfit_flags()
{
    u32 bits = 0;
    u32 options = g_field_context_ref->context->battle_options;
    bits |= (options & BATTLE_OPTION_FAYT_HOLIDAY) ? LibBattleSetup::OUTFIT_FAYT_HOLIDAY : 0;
    bits |= (options & BATTLE_OPTION_FAYT_SIMULATOR) ? LibBattleSetup::OUTFIT_FAYT_SIMULATOR : 0;
    bits |= (options & BATTLE_OPTION_SOPHIA_SIMULATOR) ? LibBattleSetup::OUTFIT_SOPHIA_SIMULATOR : 0;
    bits |= (options & BATTLE_OPTION_FAYT_HOLIDAY_UNUSED) ? LibBattleSetup::OUTFIT_FAYT_HOLIDAY_UNUSED : 0;
    bits |= (options & BATTLE_OPTION_SOPHIA_HOLIDAY) ? LibBattleSetup::OUTFIT_SOPHIA_HOLIDAY : 0;
    return bits;
}

/**
 * @brief Skip the files that are done or not needed, and finish the preload when none is left.
 * @return True when every request is done.
 */
inline bool FieldBattleResourcePreloader::skip_finished_requests()
{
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
        return true;
    }

    request_state = FIELD_REQUEST_IDLE;
    return false;
}

/** @brief Finish the current read and go to the next file. */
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
            u8 flags = outfit_flags();
            LibBattleSetup source;
            source.prepare(battle_id, battle_formation, battle_area, flags);
            reconcile_requests(&source);
            resource_plan.reset();
            resource_plan.prepare(battle_id, battle_formation, battle_area, flags);
        }

        skip_finished_requests();
    }

    callback_ready = 0;
}

/**
 * @brief Point the requests at a new list of files, keeping the ones that stay the same.
 * @param source New list.
 */
void FieldBattleResourcePreloader::reconcile_requests(LibBattleSetup* source)
{
    for (s32 i = 0; i < BATTLE_PRELOAD_REQUEST_COUNT; i++)
    {
        FieldPreloadRequest* record = &requests[i];

        if (i == LibBattleSetup::PREPARED_COMMON)
        {
            record->file_key = FIELD_BATTLE_RESOURCE_PROGRAM;
            record->set_capacity(battle_program_size());
            record->slot_index = i;
            record->kind = BATTLE_RECORD_KIND;
            record->is_unaligned = 1;
            record->cancel_pending = 0;
            continue;
        }

        if (i == LibBattleSetup::PREPARED_MUSIC && !include_music)
        {
            record->release();
            record->is_loaded = 1;
            continue;
        }

        if (source->get_file_key(i) == -1)
        {
            record->release();
            record->is_loaded = 1;
            // The original also looks up the old file here and ignores it.
            resource_plan.get_file_key(i);
            continue;
        }

        record->is_loaded = 0;

        if (resource_plan.get_file_key(i) != source->get_file_key(i))
        {
            record->release();
            s32 size = -1;

            if (i == LibBattleSetup::PREPARED_MUSIC)
            {
                size = MUSIC_BUFFER_SIZE;
            }

            s32 value = source->get_file_key(i);
            record = &requests[i];
            record->file_key = value;

            if (size <= 0)
            {
                record->set_capacity(resident_get_resource_size(g_resource_archive, record->file_key));
            }
            else
            {
                record->set_capacity(size);
            }

            record->slot_index = i;
            record->kind = BATTLE_RECORD_KIND;
            record->is_unaligned = 1;
            record->read_complete = 0;
        }
    }

    current_request = 0;
}

/**
 * @brief Cancel a request's read; its data doesn't count even when it still arrives.
 * @param record Request to cancel.
 */
static inline void cancel_read(FieldPreloadRequest* record)
{
    u32 byte_count = record->byte_capacity;
    u32 buffer_address = record->buffer_address();
    resident_cancel_resource_requests(g_resource_queue, record->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0);
    record->read_complete = 0;
    record->cancel_pending = 1;
}

/** @brief List the selected battle's files again, and cancel the reads that it no longer needs. */
void FieldBattleResourcePreloader::rebuild_requests()
{
    start_delay = REBUILD_DELAY_UPDATES;
    LibBattleSetup source;
    u8 flags = outfit_flags();
    source.prepare(battle_id, battle_formation, battle_area, flags);
    request_count = request_capacity = BATTLE_PRELOAD_REQUEST_COUNT;

    if (request_state == FIELD_REQUEST_READING)
    {
        refresh_pending = 1;
        callback_ready = 1;

        for (s32 i = 1; i < BATTLE_PRELOAD_REQUEST_COUNT; i++)
        {
            FieldPreloadRequest* record = &requests[i];

            if (resource_plan.get_file_key(i) != source.get_file_key(i))
            {
                cancel_read(record);
            }
            else
            {
                u32 byte_count = record->byte_capacity;
                u32 buffer_address = record->buffer_address();
                record->request_address = resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0);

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
        resource_plan.reset();
        resource_plan.prepare(battle_id, battle_formation, battle_area, flags);
        skip_finished_requests();
    }
}

/**
 * @brief Select the battle to preload and list its files.
 * @param id Battle id.
 * @param area Battle area.
 * @param formation Enemy formation.
 * @param tutorial Battle tutorial, or -1 for none.
 * @param with_music Whether to preload the start of the battle music too.
 */
void FieldBattleResourcePreloader::select_battle(s32 id, s32 area, u8 formation, s8 tutorial, bool with_music)
{
    battle_id = id;
    battle_area = area;
    battle_formation = formation;
    include_music = with_music;
    tutorial_id = tutorial;
    rebuild_requests();
}

/**
 * @brief Have the map loaders give up their buffers, and report whether one is still busy.
 * @param preloader Battle preloader that wants to read.
 * @return True when the battle's files have to wait.
 */
static inline bool map_loader_busy(FieldBattleResourcePreloader* preloader)
{
    FieldResourceLoaderList* owner = static_cast<FieldResourceLoaderList*>(preloader->owner);
    FieldListLinks* link = owner->list_head();
    bool busy = false;

    for (;;)
    {
        link = link->next;

        if (owner->list_head() == link)
        {
            break;
        }

        FieldResourceLoadTask* item = static_cast<FieldResourceLoadTask*>(link);

        if (item->get_load_kind() == FIELD_LOAD_KIND_CONTEXT && preloader != item && item->poll_request_release() == FIELD_RELEASE_STILL_HELD)
        {
            busy = true;
        }
    }

    return busy;
}

/**
 * @brief Read the next file when nothing else is loading and there is enough memory.
 * @param cancel One to cancel the reads, zero to go on.
 */
void FieldBattleResourcePreloader::update_requests(s32 cancel)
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
            FieldResourcePreloader::update_requests(cancel);
        }

        return;
    }

    if (flags->menu_open)
    {
        if (request_state == FIELD_REQUEST_RECLAIMING || request_state == FIELD_REQUEST_REMOVING)
        {
            FieldResourcePreloader::update_requests(cancel);
            return;
        }

        if (request_state == FIELD_REQUEST_READING)
        {
            cancel = 1;
        }
        else
        {
            return;
        }
    }

    if (request_state == FIELD_REQUEST_IDLE && cancel == 0)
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

            if (map_loader_busy(this))
            {
                return;
            }
        }

        if (lib_largest_free_block() < READ_FREE_MEMORY)
        {
            return;
        }

        if (skip_finished_requests())
        {
            return;
        }

        FieldPreloadRequest* record = &requests[current_request];
        record->release_buffer();

        if (!record->buffer_address())
        {
            u32 byte_count = record->byte_capacity;
            FlushCache(0);
            void* buffer = lib_allocate_highest(byte_count, 0x40);

            if (!buffer)
            {
                return;
            }

            record->buffer_base = reinterpret_cast<u32>(buffer);
            record->borrows_buffer = 0;
        }

        start_current_read();
        return;
    }

    if (request_state == FIELD_REQUEST_READING && cancel == 1)
    {
        for (s32 i = 0; i < request_count; i++)
        {
            cancel_read(&requests[i]);
        }

        current_request = 0;
        request_state = FIELD_REQUEST_CANCELLED;
        return;
    }

    FieldResourcePreloader::update_requests(cancel);
}
