#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/field_sounds.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1070-00/debug_build.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libkernl_00121940.h"
#include "main/release_queue.h"
#include "main/resident_data.h"
#include "main/sound_set.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/transitions.h"

extern const char g_read_finish_battle_text[];
extern const char g_delete_format[];
extern const char g_del_btl_data_format[];
extern const char g_read_finish_battle_run_text[];
extern const char g_read_file_adr_format_3[];
extern const char g_read_data_text_3[];
extern const char g_read_data_destruction_text_9[];
extern const char g_read_data_destruction_text_10[];
extern const char g_read_data_destruction_text_11[];
extern const char g_read_data_destruction_text_12[];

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

/** @brief Clear the requests without freeing their buffers. */
void FieldResourcePreloader::reset_requests()
{
    s32 i;

    if (requests)
    {
        for (i = 0; i < request_capacity; i++)
        {
            FieldPreloadRequest* record = &requests[i];
            record->file_key = -1;
            record->buffer_base = 0;
            record->request_address = 0;
            record->is_loaded = 0;
            record->release_when_done = 1;
            record->borrows_buffer = 0;
            record->is_unaligned = 0;
            record->slot_index = 0;
            record->kind = 0;
        }
    }

    completion_callback = 0;
    unk2f = 0;
    request_count = 0;
    current_request = 0;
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

        requests[i].read_complete = 0;
        requests[i].FieldResourceRequest::reset_request();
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
    u32 bits;
    u32 options = g_field_context_ref->context->battle_options;
    bits = 0;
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
        printf(g_read_finish_battle_text);
        return true;
    }

    request_state = FIELD_REQUEST_IDLE;
    return false;
}

/** @brief Finish the current read and go to the next file. */
void FieldBattleResourcePreloader::advance_requests()
{
    if (!static_cast<const FieldBattleResourcePreloader*>(this)->callback_ready)
    {
        return;
    }

    callback_ready = 0;

    if (request_state == FIELD_REQUEST_READING)
    {
        requests[current_request].read_complete = 1;

        if (refresh_pending)
        {
            u8 flags = outfit_flags();
            refresh_pending = 0;
            LibBattleSetup source;
            source.prepare(battle_id, battle_formation, battle_area, flags);
            reconcile_requests(&source);
            resource_plan.reset();
            resource_plan.prepare(battle_id, battle_formation, battle_area, flags);
        }

        skip_finished_requests();
    }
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
            continue;
        }

        if (i == LibBattleSetup::PREPARED_MUSIC && !include_music)
        {
            if (record->buffer_address())
            {
                printf(g_delete_format, record->file_key);
            }

            record->release();
            record->is_loaded = 1;
            continue;
        }

        if (source->get_file_key(i) == -1)
        {
            if (record->buffer_address())
            {
                printf(g_del_btl_data_format, record->file_key);
            }

            record->release();
            record->is_loaded = 1;
            // The original also looks up the old file here and ignores it.
            resource_plan.get_file_key(i);
            continue;
        }

        record->is_loaded = 0;

        if (resource_plan.get_file_key(i) != source->get_file_key(i))
        {
            if (record->buffer_address())
            {
                printf(g_del_btl_data_format, record->file_key);
            }

            record->read_complete = 0;
            record->release();
            s32 size = -1;

            if (i == LibBattleSetup::PREPARED_MUSIC)
            {
                size = MUSIC_BUFFER_SIZE;
            }

            requests[i].file_key = source->get_file_key(i);

            if (size <= 0)
            {
                requests[i].set_capacity(resident_get_resource_size(g_resource_archive, requests[i].file_key));
            }
            else
            {
                requests[i].set_capacity(size);
            }

            requests[i].slot_index = i;
            requests[i].kind = BATTLE_RECORD_KIND;
            requests[i].is_unaligned = 1;
        }
    }

    current_request = 0;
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

        for (s32 i = 1; i < BATTLE_PRELOAD_REQUEST_COUNT; i++)
        {
            FieldPreloadRequest* record = &requests[i];

            if (resource_plan.get_file_key(i) != source.get_file_key(i))
            {
                u32 byte_count = record->byte_capacity;
                u32 buffer_address = record->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, record->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0);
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

        if (item->get_load_kind() == FIELD_LOAD_KIND_CONTEXT && preloader != item && item->poll_request_release() == FIELD_RELEASE_FREED)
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
            request_state = FIELD_REQUEST_COMPLETE;
            printf(g_read_finish_battle_run_text);
        }
        else
        {
            FieldResourcePreloader::update_requests(cancel);
        }

        return;
    }

    if (flags->menu_open)
    {
        if (request_state == FIELD_REQUEST_RECLAIMING)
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
        if (!(context->sounds->music_delay <= 0.0f))
        {
            return;
        }

        if (g_resource_archive->read_busy || resident_update_resource_queue(g_resource_queue))
        {
            return;
        }

        if (resident_sound_bank_set_get_pending(g_field_context_ref->context->sound_banks))
        {
            return;
        }

        if (current_request == 0)
        {
            if (start_delay)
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

        const FieldPreloadRequest* next = &requests[current_request];

        if (!next->buffer_address())
        {
            u32 byte_count = next->byte_capacity;
            FlushCache(0);
            void* buffer = lib_allocate_highest(byte_count, 0x40);

            if (!buffer)
            {
                return;
            }

            FieldPreloadRequest* record = &requests[current_request];
            record->buffer_base = reinterpret_cast<u32>(buffer);
            record->borrows_buffer = 0;
        }

        start_current_read();
        return;
    }

    FieldResourcePreloader::update_requests(cancel);
}

#define FIELD_LOADER_READ_MESSAGE g_read_file_adr_format_3
#define FIELD_LOADER_WATCH_NAME g_read_data_text_3
#define FIELD_LOADER_RECLAIMED_MESSAGE g_read_data_destruction_text_9
#define FIELD_LOADER_REMOVED_MESSAGE g_read_data_destruction_text_10
#define FIELD_LOADER_RELEASED_MESSAGE g_read_data_destruction_text_11
#define FIELD_LOADER_DELETED_MESSAGE g_read_data_destruction_text_12
#define FIELD_LOADER FieldResourcePreloader
#define FIELD_LOADER_REQUEST FieldPreloadRequest
#define FIELD_LOADER_ALLOCATE allocate_preload_buffer
#define FIELD_LOADER_ADVANCE_LAST
#include "overlays/1070-00/resource_loader_methods.h"
#include "overlays/1070-00/resource_loader_allocate.h"
